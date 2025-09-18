#include "bloom.h"
#include <assert.h>

int main(void)
{
    bloom_t b;

    int ok = bloom_init(&b, 1 << 18, 5, 1234);
    assert(ok && "bloom_init failed");

    bloom_add(&b, "foo");
    assert(bloom_maybe_contains(&b, "foo") == 1);

    bloom_free(&b);
    return 0;
}
