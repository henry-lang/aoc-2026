#ifndef AOC_QUEUE_H
#define AOC_QUEUE_H

#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>

#define QUEUE(N, T) \
typedef struct { T *data; size_t head, len, cap; } N; \
static inline void N##_push(N *q, T value) { \
    if (q->len == q->cap) { \
        size_t cap = q->cap ? 2 * q->cap : 16; \
        if (cap <= q->cap || cap > SIZE_MAX / sizeof(T)) abort(); \
        T *data = malloc(cap * sizeof(T)); \
        if (!data) abort(); \
        for (size_t i = 0; i < q->len; i++) \
            data[i] = q->data[(q->head + i) % q->cap]; \
        free(q->data); \
        q->data = data; \
        q->head = 0; \
        q->cap = cap; \
    } \
    q->data[(q->head + q->len) % q->cap] = value; \
    q->len++; \
} \
static inline bool N##_pop(N *q, T *out) { \
    if (!q->len) return false; \
    *out = q->data[q->head]; \
    q->head = (q->head + 1) % q->cap; \
    q->len--; \
    return true; \
} \
static inline void N##_free(N *q) { \
    free(q->data); \
    *q = (N){0}; \
}

#endif
