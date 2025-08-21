#ifndef STRATA_BIT_H
#define STRATA_BIT_H

#include <stddef.h>
#include <stdint.h>

static int bit_popcount(size_t n);
static int bit_clz(size_t n);
static size_t bit_round_up_pow2(size_t n);

// XXX
static inline int bit_popcount(size_t n) { return __builtin_popcountl(n); }
static inline int bit_clz(size_t n) { return __builtin_clzl(n); }

static inline size_t bit_round_up_pow2(size_t n) {
    return !n ? 1 : (size_t)1 << (SIZE_WIDTH - bit_clz(n - 1));
}

#endif
