#ifndef AOC_HASHMAP_H
#define AOC_HASHMAP_H

#include <stdlib.h>
#include <string.h>

static inline size_t hm_int(int k) {
    unsigned x = (unsigned)k;
    return x ^ (x >> 15);
}

static inline size_t hm_str(const char *s) {
    size_t h = 5381;
    while (*s) h = h * 33 + (unsigned char)*s++;
    return h;
}

static inline char *hm_copy(const char *s) {
    size_t n = strlen(s) + 1;
    char *p = malloc(n);
    if (!p) abort();
    return memcpy(p, s, n);
}

#define INT_MAP(N, T) HM_DEFINE(N, T, int, hm_int, HM_EQ, HM_ID, HM_SKIP)
#define STR_MAP(N, T) HM_DEFINE(N, T, const char *, hm_str, HM_SAME, hm_copy, HM_DROP)

#define HM_EQ(a,b) ((a) == (b))
#define HM_SAME(a,b) (strcmp(a,b) == 0)
#define HM_ID(k) (k)
#define HM_SKIP(k) ((void)0)
#define HM_DROP(k) free((void *)(k))

#define HM_DEFINE(N, T, K, hash, eq, copy, drop) \
typedef struct N##_entry { \
    K key; \
    T value; \
    struct N##_entry *next; \
} N##_entry; \
typedef struct { N##_entry **buckets; size_t len, cap; } N; \
static inline T *N##_get(const N *m, K key) { \
    if (!m->cap) return NULL; \
    N##_entry *p = m->buckets[hash(key) % m->cap]; \
    for (; p; p = p->next) \
        if (eq(p->key, key)) return &p->value; \
    return NULL; \
} \
static inline void N##_put(N *m, K key, T value) { \
    T *v = N##_get(m, key); \
    if (v) { *v = value; return; } \
    if (m->len == m->cap) { \
        size_t cap = m->cap ? 2 * m->cap : 16; \
        if (!cap) abort(); \
        N##_entry **b = calloc(cap, sizeof *b); \
        if (!b) abort(); \
        for (size_t i = 0; i < m->cap; i++) { \
            N##_entry *p = m->buckets[i]; \
            while (p) { \
                N##_entry *next = p->next; \
                size_t j = hash(p->key) % cap; \
                p->next = b[j]; \
                b[j] = p; \
                p = next; \
            } \
        } \
        free(m->buckets); \
        m->buckets = b; \
        m->cap = cap; \
    } \
    size_t i = hash(key) % m->cap; \
    N##_entry *p = malloc(sizeof *p); \
    if (!p) abort(); \
    *p = (N##_entry){copy(key), value, m->buckets[i]}; \
    m->buckets[i] = p; \
    m->len++; \
} \
static inline void N##_free(N *m) { \
    for (size_t i = 0; i < m->cap; i++) { \
        N##_entry *p = m->buckets[i]; \
        while (p) { \
            N##_entry *next = p->next; \
            drop(p->key); \
            free(p); \
            p = next; \
        } \
    } \
    free(m->buckets); \
    *m = (N){0}; \
}

#endif

