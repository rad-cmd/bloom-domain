#include "bloom.h"
#include <stdio.h>

int main(void) {
    bloom_t b;
    if (!bloom_init(&b, 1<<20, 7, 0xC0FFEE)) return 1;
    bloom_add(&b, "example.com");
    printf("example.com? %d\n", bloom_maybe_contains(&b, "example.com"));
    printf("not-example.com? %d\n", bloom_maybe_contains(&b, "not-example.com"));
    bloom_free(&b);
    return 0;
}