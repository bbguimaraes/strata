#ifndef STRATA_OS_SOCKET_H
#define STRATA_OS_SOCKET_H

#include <stdbool.h>

/**
  * Creates a Unix socket at \p path.
  *
  * The returned socket is bound and ready to accept connections (see POSIX \c
  * listen(2) for the \p backlog argument).
  */
int socket_create_unix(const char *path, int backlog);

/** Closes the socket listening at \p path and unlinks the file. */
bool socket_destroy(const char *path, int fd);

/**
  * Accepts a new connection via socket \c fd.
  *
  * Returns the new client socket, or \c -1 in case of errors (see POSIX \c
  * accept(2)).  \p path is informational and only used in error messages.
  */
int socket_accept(const char *path, int fd);

/** Connect to the server Unix socket at \p path (see POSIX \c connect(2)). */
int socket_connect(const char *path);

#endif
