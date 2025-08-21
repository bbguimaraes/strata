#include "../exec.h"

#include <errno.h>

#include <poll.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

#include "../../buffer.h"
#include "../../log.h"

#include "../io.h"

static bool wait_for_pid(pid_t pid) {
    int status;
    if(waitpid(pid, &status, 0) == -1) {
        LOG_ERRNO("wait", 0);
        return false;
    }
    if(WIFSIGNALED(status)) {
        LOG_ERR("child killed by signal: %d\n", WTERMSIG(status));
        return false;
    }
    if(WIFEXITED(status)) {
        if((status = WEXITSTATUS(status))) {
            LOG_ERR("child exited: %d\n", status);
            return false;
        }
        return true;
    }
    LOG_ERR("waitpid: unknown status: 0x%x\n", status);
    return false;
}

static bool fd_dup2(int fd, int dst) {
    return dup2(fd, dst) != -1
        || (LOG_ERRNO("dup2(%d, %d)", fd, dst), false);
}

static ssize_t buffer_read(int fd, struct buffer *b) {
    if(b->n == b->cap)
        buffer_reserve(b, (b->cap ? b->cap : 1) << 1);
    const size_t n = (size_t)(b->cap - b->n);
    const ssize_t r = read(fd, (char*)b->p + b->n, n);
    if(r == -1)
        LOG_ERRNO("read(%d)", fd);
    else
        b->n += (size_t)r;
    return r;
}

static bool buffer_write(int fd, struct buffer *b) {
    const ssize_t w = write(fd, b->p, b->n);
    if(w == -1)
        return LOG_ERRNO("write(%d)", fd), false;
    b->p = (char*)b->p + w;
    b->n -= (size_t)w;
    return true;
}

static bool setup_pipe(int *r, int *w) {
    union { int a[2]; struct { int r, w; };} p;
    if(pipe(p.a) == -1)
        return LOG_ERRNO("pipe", 0), false;
    *r = p.r, *w = p.w;
    return true;
}

static bool setup_bidirectional_pipe(int *r0, int *w0, int *r1, int *w1) {
    int tmp_r0, tmp_w0;
    if(!setup_pipe(&tmp_r0, &tmp_w0))
        return false;
    int tmp_r1, tmp_w1;
    if(!setup_pipe(&tmp_r1, &tmp_w1)) {
        file_close(tmp_r0);
        file_close(tmp_w0);
        return false;
    }
    *r0 = tmp_r0, *w0 = tmp_w0;
    *r1 = tmp_r1, *w1 = tmp_w1;
    return true;
}

bool exec(const char *file, const char *const *argv) {
    const pid_t p = fork();
    if(p == -1)
        return LOG_ERRNO("fork", 0), false;
    if(p)
        return wait_for_pid(p);
    execvp(file, (char *const*)argv);
    LOG_ERRNO("execvp", 0);
    _exit(1);
}

static bool exec_with_pipes(
    const char *file, const char *const *argv,
    pid_t *pid, int *r, int *w)
{
    int parent_r, parent_w, child_r, child_w;
    if(!setup_bidirectional_pipe(&parent_r, &parent_w, &child_r, &child_w))
        return false;
    *r = child_r;
    *w = parent_w;
    const pid_t p = fork();
    if(p == -1)
        return LOG_ERRNO("fork", 0), false;
    if(p) {
        *pid = p;
        bool ret = true;
        ret = file_close(parent_r) && ret;
        ret = file_close(child_w) && ret;
        ret = wait_for_pid(p) && ret;
        return ret;
    } else {
        if(!(
            file_close(parent_w)
            && file_close(child_r)
            && fd_dup2(parent_r, 0)
            && fd_dup2(child_w, 1)
        ))
            _exit(1);
        execvp(file, (char *const*)argv);
        LOG_ERRNO("execlp", 0);
        _exit(1);
    }
}

bool exec_filter(
    const char *file, const char *const *argv,
    struct buffer input, struct buffer *output)
{
    pid_t pid;
    int r, w;
    if(!exec_with_pipes(file, argv, &pid, &r, &w))
        return false;
    struct pollfd v[] = {
        {.events = POLLIN, .fd = r},
        {0},
    };
    if(input.p)
        v[1] = (struct pollfd){.events = POLLOUT, .fd = w};
    else if(!file_close(w))
        return false;
    bool ret = false;
    for(nfds_t n = ARRAY_SIZE(v); n;) {
        int n_events = poll(v, n, -1);
        if(n_events == -1) {
            if(errno == EINTR)
                continue;
            LOG_ERRNO("poll", 0);
            goto err;
        }
        for(size_t i = 0; n_events; ++i) {
            assert(i < ARRAY_SIZE(v));
            const short revents = v[i].revents;
            if(!revents)
                continue;
            --n_events;
            v[i].revents = 0;
            if(revents & POLLERR) {
                LOG_ERR("poll: POLLERR: %d\n", v[i].fd);
                goto err;
            }
            if(v[i].fd == r) {
                switch(buffer_read(r, output)) {
                case -1:
                    goto err;
                case 0:
                    if(!file_close(r))
                        goto err;
                    v[0] = v[--n];
                    break;
                }
            } else if(v[i].fd == w) {
                if(!buffer_write(w, &input))
                    goto err;
                if(input.n)
                    continue;
                if(!file_close(w))
                    goto err;
                --n;
            }
        }
    }
    ret = true;
err:
    if(v[0].events)
        ret = file_close(v[0].fd) && ret;
    if(v[1].events)
        ret = file_close(v[1].fd) && ret;
    ret = wait_for_pid(pid) && ret;
    return ret;
}
