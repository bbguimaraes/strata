#ifndef STRATA_OS_EXEC_H
#define STRATA_OS_EXEC_H

#include <stdbool.h>

struct buffer;

/**
  * Executes the command \p file with argument vector \p argv.
  * \p file is resolved using path resolution (\see execvp).  Returns \c true if
  * the execution of the command succeeds and it terminates normally.
  */
bool exec(const char *file, const char *const *argv);

/**
  * Executes a command and returns its output.
  *
  * Execution is equivalent to \see exec.
  *
  * \param input if not null, it is written to the standard input of the child
  * \param output if not null, the output of the child is written to it
  */
bool exec_filter(
    const char *file, const char *const *argv,
    struct buffer input, struct buffer *output);

#endif
