#ifndef STRATA_OS_IO_H
#define STRATA_OS_IO_H

#include <stdbool.h>
#include <stddef.h>

/** Calls \c close(2) and reports errors. */
bool file_close(int fd);

/** Calls \c read(2) and reports errors. */
bool file_read(int fd, char *buffer, size_t *n);

/**
 * Repeatedly calls \c read(2) until all data are read.
 * \returns \c true iff \c n bytes were read without error.
 */
bool file_read_all(int fd, char *buffer, size_t n);

/** Calls \c write(2) and reports errors. */
bool file_write(int fd, const char *buffer, size_t *n);

/**
 * Repeatedly calls \c write(2) until all data are written.
 * \returns \c true iff \c n bytes were written without error.
 */
bool file_write_all(int fd, const char *buffer, size_t n);

/**
  * Polls the list of file descriptors for input events.
  *
  * See POSIX \c poll(2) for details.  Returns a pointer to the first descriptor
  * in \p fds which receives a \c POLL_IN event, or \c NULL in case of errors
  * (including \c POLL_HUP, \c POLL_ERR, etc.).
  */
const int *file_poll(int n, const int fds[static n]);

/** Data used to get/set the process signal mask. */
struct strata_signal_mask;

/**
  * Creates a file descriptor which receives signal notifications.
  *
  * See the Linux \c signalfd(2) system call for details.  The variable
  * arguments are the set of signals affected, which will be blocked (see \c
  * sigprocmask) after the file descriptor is created.
  *
  * If \p m is not null, the previous signal mask is written to it (\see
  * signal_restore_mask).
  */
int signal_fd(int fd, struct strata_signal_mask *m, ...);

/** Sets the process signal mask according to \p m. */
bool signal_restore_mask(struct strata_signal_mask *m);

#ifdef STRATA_IS_POSIX
    #include "io_posix.h"
#endif // STRATA_IS_POSIX

#endif
