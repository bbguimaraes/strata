#include "../io.h"

#include <assert.h>
#include <stdarg.h>
#include <string.h>

#include <signal.h>
#include <sys/signalfd.h>

#include "../../log.h"

static bool make_signal_set(sigset_t *s, va_list args) {
    if(sigemptyset(s) == -1)
        return LOG_ERRNO("sigemptyset", 0), false;
    for(int i; (i = va_arg(args, int));)
        if(sigaddset(s, i) == -1)
            return LOG_ERRNO("sigaddset", 0), false;
    return true;
}

int signal_fd(int fd, struct strata_signal_mask *m, ...) {
    va_list args;
    va_start(args, m);
    sigset_t ps;
    const bool ok = make_signal_set(&ps, args);
    va_end(args);
    if(!ok)
        return -1;
    if(sigprocmask(SIG_BLOCK, &ps, (sigset_t*)m) == -1)
        return LOG_ERRNO("sigprocmask", 0), -1;
    const int ret = signalfd(fd, &ps, 0);
    if(ret == -1) {
        LOG_ERRNO("signalfd", 0);
        if(sigprocmask(SIG_BLOCK, (sigset_t*)m, NULL) == -1)
            LOG_ERRNO("sigprocmask", 0);
    }
    return ret;
}

bool signal_restore_mask(struct strata_signal_mask *m) {
    sigset_t ret;
    if(sigprocmask(SIG_SETMASK, (sigset_t*)m, &ret) == -1)
        return LOG_ERRNO("sigprocmask", 0), false;
    memcpy(m, &ret, sizeof(ret));
    return true;
}
