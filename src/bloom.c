#include "bloom.h"
#include <stdlib.h>
#include <string.h>

static uint64_t hash64(uint64_t x) {
    x ^= x >> 33;
    x *= 0xff51afd7ed558ccdULL;
    x ^= x >> 33;
    x *= 0xc4ceb9fe1a85ec53ULL;
    x ^= x >> 33;
    return x;
}

static uint64_t mix(const char *s, uint64_t seed) {
    uint64_t h = seed;
    for (const unsigned char *p = (const unsigned char*)s; *p; ++p) {
        h = hash64(h ^ *p);
    }
    return h;
}

int bloom_init(bloom_t *b, size_t nbits, size_t k, uint64_t seed) {
    if (!b || nbits == 0 || k == 0) return 0;
    size_t nbytes = (nbits + 7) / 8;
    b->bits = (uint8_t*)calloc(nbytes, 1);
    if (!b->bits) return 0;
    b->nbits = nbits;
    b->k = k;
    b->seed = seed;
    return 1;
}

void bloom_free(bloom_t *b) {
    if (b && b->bits) free(b->bits);
    if (b) { b->bits = NULL; b->nbits = 0; b->k = 0; }
}

static void setbit(uint8_t *bits, size_t i) { bits[i/8] |= (uint8_t)(1u << (i%8)); }
static int getbit(const uint8_t *bits, size_t i) { return (bits[i/8] >> (i%8)) & 1u; }

void bloom_add(bloom_t *b, const char *s) {
    uint64_t h1 = mix(s, b->seed);
    uint64_t h2 = mix(s, h1 ^ 0x9e3779b97f4a7c15ULL);
    for (size_t i = 0; i < b->k; ++i) {
        size_t idx = (size_t)((h1 + i*h2) % b->nbits);
        setbit(b->bits, idx);
    }
}

int bloom_maybe_contains(const bloom_t *b, const char *s) {
    uint64_t h1 = mix(s, b->seed);
    uint64_t h2 = mix(s, h1 ^ 0x9e3779b97f4a7c15ULL);
    for (size_t i = 0; i < b->k; ++i) {
        size_t idx = (size_t)((h1 + i*h2) % b->nbits);
        if (!getbit(b->bits, idx)) return 0;
    }
    return 1;
}