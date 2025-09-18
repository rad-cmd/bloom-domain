# Bloom Filter for Domain/URL Membership (C)

Tiny, dependency-free Bloom filter for fast membership checks (e.g., domain/URL pre-filtering).
Optimized for simplicity and reproducible builds with **CMake** and **CTest**.


## Features
- Pure C (C11), no external libs
- Simple API: `bloom_init`, `bloom_add`, `bloom_maybe_contains`
- Fast 64-bit mixing hash
- Unit tests via CTest
- GitHub Actions CI

## Build & Test
```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
ctest --test-dir build -V
```

## Demo
```bash
./build/bloom_demo
```
### Expected output:
```bash
example.com? 1
not-example.com? 0
```
## API
```bash
int  bloom_init(bloom_t *b, size_t nbits, size_t k, uint64_t seed);
void bloom_free(bloom_t *b);
void bloom_add(bloom_t *b, const char *s);
int  bloom_maybe_contains(const bloom_t *b, const char *s); // 1=maybe, 0=no
```

## Notes

Tests avoid side-effects inside `assert(...)` so they work in both Debug and Release (where NDEBUG removes assertions).

## Context

Part of my Netcraft application demonstrating clear imperative C, data-structure fundamentals, tests, and CI.

