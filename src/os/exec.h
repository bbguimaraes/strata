#ifndef STRATA_OS_EXEC_H
#define STRATA_OS_EXEC_H

#include <stdbool.h>

/**
  * Executes the command \p file with argument vector \p argv.
  * \p file is resolved using path resolution (\see execvp).  Returns \c true if
  * the execution of the command succeeds and it terminates normally.
  */
bool exec(const char *file, const char *const *argv);

#endif
