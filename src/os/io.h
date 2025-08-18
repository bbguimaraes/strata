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

#endif
