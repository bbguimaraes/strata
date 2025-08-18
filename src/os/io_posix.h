#ifndef STRATA_IO_POSIX_H
#define STRATA_IO_POSIX_H

#include <stdalign.h>

#include <signal.h>

struct strata_signal_mask {
    alignas(sigset_t) char data[sizeof(sigset_t)];
};

#endif
