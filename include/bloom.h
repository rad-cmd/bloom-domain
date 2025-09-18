#ifndef BLOOM_H
#define BLOOM_H
#include <stddef.h>
#include <stdint.h>

typedef struct {
    uint8_t *bits;
    size_t nbits;
    size_t k;
    uint64_t seed;
} bloom_t;

int bloom_init(bloom_t *b, size_t nbits, size_t k, uint64_t seed);
void bloom_free(bloom_t *b);
void bloom_add(bloom_t *b, const char *s);
int bloom_maybe_contains(const bloom_t *b, const char *s);

#endif