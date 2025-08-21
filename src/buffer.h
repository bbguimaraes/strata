#ifndef STRATA_BUFFER_H
#define STRATA_BUFFER_H

#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <string.h>

#include "bit.h"
#include "string.h"
#include "util.h"

struct buffer {
    /* Head of the array. */
    void *p;
    /** Number of bytes currently in use. */
    size_t n;
    /** Number of bytes allocated, `>=n`. */
    size_t cap;
};

static bool buffer_reserve(struct buffer *b, size_t n);
static void buffer_append(struct buffer *b, const void *s, size_t n);
static void buffer_append_str(struct buffer *b, const char *s);

static void buffer_str_append_str(struct buffer *b, const char *s);

static inline bool buffer_reserve(struct buffer *b, size_t n) {
    n = bit_round_up_pow2(n);
    if(n < b->cap)
        return true;
    if(!strata_realloc(&b->p, n))
        return false;
    b->cap = n;
    return true;
}

static inline void buffer_append(struct buffer *b, const void *p, size_t n) {
    const size_t bn = b->n, new_n = bn + n;
    if(new_n <= b->cap - bn) {
        memcpy((char*)b->p + bn, p, n);
        b->n = new_n;
        return;
    }
    buffer_reserve(b, new_n);
    memcpy((char*)b->p + bn, p, n);
    b->n = new_n;
}

static inline void buffer_str_append_str(struct buffer *b, const char *s) {
    assert(!((const char*)b->p)[b->n - 1]);
    --b->n;
    buffer_append_str(b, s);
}

static inline void buffer_append_str(struct buffer *b, const char *s) {
    char *w;
    for(;;) {
        char *p = (char*)b->p + b->n;
        char *e = (char*)b->p + b->cap;
        if((w = string_copy(p, e, s)))
            break;
        b->n = b->cap;
        s += e - p;
        buffer_reserve(b, b->cap << 1);
    }
    b->n = (size_t)(w - (char*)b->p) + 1;
}

#endif
