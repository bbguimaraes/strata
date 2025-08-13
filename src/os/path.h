#ifndef STRATA_OS_PATH_H
#define STRATA_OS_PATH_H

#include <stddef.h>

#include "const.h"

/**
  * Writes every argument into \p v, interspersing them with path separators.
  *
  * Writing starts at \p offset.  The result is null-terminated and must fit
  * into \p v (i.e. it, offset-adjusted and including the zero byte, must end
  * before \c &v[STRATA_MAX_PATH]).
  *
  * Returns a pointer to the zero byte or \c NULL (\see string_copy).
  */
char *path_join(char v[static STRATA_MAX_PATH], size_t offset, ...);

/**
  * Writes the user's home directory into \p v.
  * Returns a pointer to the zero byte or \c NULL if the path is too long (\see
  * string_copy) or cannot be determined.
  */
char *os_home_dir(char v[static STRATA_MAX_PATH]);

/**
  * Write the user's configuration directory into \p v.
  * \see os_home_dir for the possible return values.
  */
char *os_conf_dir(char v[static STRATA_MAX_PATH], const char *home);

#endif
