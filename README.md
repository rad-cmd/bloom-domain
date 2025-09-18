# Bloom Filter for Domain/URL membership (C)

Tiny C implementation with CMake + CTest. Useful for fast checks against large blocklists.

## Build
```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
ctest --test-dir build -V
```