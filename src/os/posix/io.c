#include "../io.h"

#include <assert.h>

#include <alloca.h>
#include <errno.h>
#include <poll.h>
#include <unistd.h>

#include "../../log.h"

static bool read_write_all(
    int fd, char *buffer, size_t n,
    bool (*f)(int, char*, size_t*)
) {
    while(n) {
        size_t rw = n;
        if(!f(fd, buffer, &rw))
            return false;
        assert(rw <= n);
        buffer += rw, n -= rw;
    }
    return true;
}

bool file_close(int fd) {
    return close(fd) != -1
        || (LOG_ERRNO("close(%d)", fd), false);
}

bool file_read(int fd, char *buffer, size_t *n) {
    const ssize_t r = read(fd, buffer, *n);
    if(r == -1)
        return LOG_ERRNO("read(%d)", fd), false;
    *n = (size_t)r;
    return true;
}

bool file_write(int fd, const char *buffer, size_t *n) {
    const ssize_t w = write(fd, buffer, *n);
    if(w == -1)
        return LOG_ERRNO("write(%d)", fd), false;
    *n = (size_t)w;
    return true;
}

bool file_read_all(int fd, char *buffer, size_t n) {
    return read_write_all(fd, buffer, n, file_read);
}

bool file_write_all(int fd, const char *buffer, size_t n) {
    return read_write_all(
        fd, (char*)buffer, n,
        (bool(*)(int, char*, size_t*))file_write);
}

const int *file_poll(int n, const int fds[static n]) {
    struct pollfd *const v = alloca((size_t)n * sizeof(*v));
    if(!v)
        return LOG_ERRNO("alloca(%zu)", (size_t)n * sizeof(*v)), NULL;
    for(int i = 0; i != n; ++i)
        v[i] = (struct pollfd){.events = POLLIN, .fd = fds[i]};
retry: ;
    if(poll(v, (nfds_t)n, -1) == -1) {
        if(errno == EINTR)
            goto retry;
        return LOG_ERRNO("poll", 0), NULL;
    }
    for(int i = 0;; ++i) {
        assert(i != n);
        const short revents = v[i].revents;
        if(!revents)
            continue;
        if(revents & POLLIN)
            return fds + i;
        else if(revents & POLLERR) {
            LOG_ERR("poll: POLLERR: %d\n", v[i].fd);
            return NULL;
        } else if(revents & POLLHUP) {
            LOG_ERR("poll: POLLHUP: %d\n", v[i].fd);
            return NULL;
        }
    }
}
