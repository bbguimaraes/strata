#ifndef STRATA_STRING_H
#define STRATA_STRING_H

#include <stdarg.h>
#include <stddef.h>

/**
  * Copies the string \p src into the delimited range <tt>[b, e)</tt>.
  *
  * \p src must be null-terminated.  A pointer to the zero byte in the
  * destination is returned (useful for concatenation).  No padding is added at
  * the end (contrary to \c strncpy).
  *
  * The destination range is not padded and is completely filled: if the source
  * (including the zero byte) does not fit into the destination range, it will
  * not be null-terminated (contrary to \c stpecpy), and \c NULL will be
  * returned.
  *
  * See \c string_copying(7) for the different approaches to this operation.
  */
static char *string_copy(
    char *restrict b, char *restrict e, const char *restrict src);

static inline char *string_copy(
    char *restrict b, char *restrict e, const char *restrict src)
{
    for(; b != e; ++b, ++src)
        if(!(*b = *src))
            return b;
    return NULL;
}

#endif
