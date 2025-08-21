#include "../exec.h"

#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

#include "../../log.h"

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
