#include <stdlib.h>
#include <limits.h>

#define CHECK(x) if (!(x)) abort()
#define ROTL(x) __builtin_rotateleft32(x, 4)
#define CLZLL(x) __builtin_clzll(x)
#define SAME(a, b, n) (__builtin_memcmp(a, b, n) == 0)
#define PREFETCH(p) __builtin_prefetch(p)
#define PREFETCH_WRITE(p) __builtin_prefetch(p, 1, 3)

static void rotate(unsigned char c, unsigned short s, unsigned int i, unsigned long long l, unsigned n) {
    CHECK(__builtin_rotateleft8(c, n) == 0x21);
    CHECK(__builtin_rotateleft16(s, n) == 0x2341);
    CHECK(__builtin_rotateleft32(i, n) == 0x23456781);
    CHECK(__builtin_rotateleft64(l, n) == 0x23456789abcdef01);
    CHECK(__builtin_rotateright8(c, n) == 0x21);
    CHECK(__builtin_rotateright16(s, n) == 0x4123);
    CHECK(__builtin_rotateright32(i, n) == 0x81234567);
    CHECK(__builtin_rotateright64(l, n) == 0x0123456789abcdef);
    CHECK(__builtin_rotateleft32(i, 0) == i);
    CHECK(__builtin_rotateleft32(i, 36) == 0x23456781);
}

static void count(unsigned long l, unsigned long long ll) {
    CHECK(__builtin_clzl(l) == (int)sizeof(long) * CHAR_BIT - 5);
    CHECK(__builtin_clzll(ll) == 59);
    CHECK(__builtin_ctzl(l) == 4);
    CHECK(__builtin_ctzll(ll << 32) == 36);
    CHECK(__builtin_popcountl(l) == 1);
    CHECK(__builtin_popcountll(ll | ll << 40) == 2);
}

static void memory(void) {
    char buf[] = "abcdef";
    CHECK(__builtin_memmove(buf + 1, buf, 4) == buf + 1);
    CHECK(__builtin_memcmp(buf, "aabcdf", 7) == 0);
    CHECK(__builtin_memcmp("\xff", "a", 1) > 0);
    CHECK(__builtin_memcmp("a", "b", 1) < 0);
    CHECK(__builtin_memcmp("a", "b", 0) == 0);
    __builtin_memmove(buf, buf + 1, 4);
    CHECK(SAME(buf, "abcddf", 6));
    __builtin_prefetch(buf);
    __builtin_prefetch(buf, 1);
    __builtin_prefetch(buf, 0, 2);
}

int main(void) {
    rotate(0x12, 0x1234, 0x12345678, 0x123456789abcdef0, 4);
    count(16, 16);
    memory();
    int x = 0;
    PREFETCH(&x);
    PREFETCH_WRITE(&x);
    CHECK(ROTL(0x12345678u) == 0x23456781);
    CHECK(CLZLL(1ull) == 63);
    return 0;
}

// run
