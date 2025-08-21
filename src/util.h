#ifndef STRATA_UTIL_H
#define STRATA_UTIL_H

#include <stdbool.h>
#include <stddef.h>
#include <stdlib.h>

#include "log.h"

#define MIN(x, y) ((y) < (x) ? (y) : (x))
#define MAX(x, y) ((y) > (x) ? (y) : (x))

/** Number of elements in array. */
#define ARRAY_SIZE(x) (sizeof(x) / sizeof(*x))
/** Pointer to the location after the last element of an array. */
#define ARRAY_END(x) ((x) + ARRAY_SIZE(x))

/** Calls \c malloc(2) and logs errors. */
static void *strata_malloc(size_t n);

/** Calls \c realloc(2) and logs errors. */
static bool strata_realloc(void **p, size_t n);

static inline void *strata_malloc(size_t n) {
    void *const ret = malloc(n);
    if(!ret)
        LOG_ERRNO("malloc(%zu)", n);
    return ret;
}

static inline bool strata_realloc(void **p, size_t n) {
    void *const ret = realloc(*p, n);
    if(!ret)
        LOG_ERRNO("realloc(%p, %zu)", p, n);
    return (*p = ret);
}

#endif
