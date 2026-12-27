#include <stdlib.h>
#include <string.h>

typedef unsigned int __attribute__((aligned(16))) A16;
typedef unsigned int __attribute__((aligned(1))) U32;
typedef int __attribute__((aligned(1))) int1;
typedef struct { int x; int a[2]; } S;
typedef S S1 __attribute__((aligned(1)));

struct high { char a; A16 b; char c; };
struct low { char a; U32 b; const U32 c; };
struct array { char a; U32 b[2]; const U32 c[2]; };
struct record { char a; S1 s; };
struct __attribute__((packed, aligned(4))) packed_aligned { char a; int b; short c; };

#define CHECK(x) if (!(x)) abort()
#define OFFSET(p, field) ((char *)&(p)->field - (char *)(p))

static void offsets(struct high *h, struct low *l, struct record *r, struct packed_aligned *p) {
    CHECK(OFFSET(h, b) == 16);
    CHECK(OFFSET(h, c) == 20);
    CHECK((char *)(h + 1) - (char *)h == 32);
    CHECK((char *)(r + 1) - (char *)r == 13);
    CHECK((char *)(p + 1) - (char *)p == 8);
#ifndef __MINGW32__
    CHECK(OFFSET(l, b) == 1);
    CHECK(OFFSET(l, c) == 5);
    CHECK((char *)(l + 1) - (char *)l == 9);
#endif
}

static unsigned read_u32(const void *p) { return *(const U32 *)p; }
static void write_u32(void *p, unsigned v) { *(U32 *)p = v; }
static void add_u32(void *p, unsigned v) { *(U32 *)p += v; }
static unsigned index_u32(const void *p, int i) { return ((const U32 *)p)[i]; }
static int member(const void *p) { return ((const S1 *)p)->x + ((const S1 *)p)->a[1]; }

static void pointers(void) {
    unsigned char bytes[16] = {0};
    for (int i = 0; i < 4; i++) {
        write_u32(bytes + i, 0x01010101u * (i + 1));
        CHECK(read_u32(bytes + i) == 0x01010101u * (i + 1));
    }
    write_u32(bytes + 1, 3);
    write_u32(bytes + 9, 4);
    CHECK(member(bytes + 1) == 7);
    add_u32(bytes + 9, 5);
    CHECK(index_u32(bytes + 1, 2) == 9);
}

// The address of a member that is not aligned.
static void addresses(struct packed_aligned *p) {
    int value = 6;
    memcpy(&p->b, &value, sizeof(value));
    CHECK(*&p->b == 6);
    CHECK((char *)&p->b == (char *)p + 1);
    CHECK(&p->b == &p->b);
    CHECK(&p->b);
    CHECK(!!&p->b && (p ? 1 : 0));
}

static void arrays(void) {
    struct array s = {0, {1, 2}, {3, 4}};
    struct array *p = &s;
    unsigned value = 6;
    memcpy(s.b, &value, sizeof(value));
    memcpy(&p->b[1], p->b, sizeof(value));
    CHECK(p->b[0] == 6 && s.b[1] == 6);
    CHECK(memcmp(p->b, s.b, sizeof(s.b)) == 0);
    memcpy(&value, p->c, sizeof(value));
    CHECK(value == 3 && *p->c == 3);
    CHECK(p->b == s.b && p->b);
}

// All of these pointer types are compatible in C.
typedef void (*callback)(int *);
typedef void (*callback1)(int1 *);
static void increment(int *p) { *p += 1; }
static callback1 convert(callback cb) { return cb; }
static int *choose(int first, int *a, int1 *b) { return first ? a : b; }
static int *load_int(int1 **p) { int **q = p; return *q; }

static void conversions(void) {
    int a = 1, b = 2;
    int1 *p = &b;
    convert(increment)(p);
    CHECK(b == 3);
    CHECK(*choose(1, &a, &b) == 1);
    CHECK(*choose(0, &a, &b) == 3);
    CHECK(load_int(&p) == &b);
}

static A16 global;

int main(void) {
    struct high h[2];
    struct low l[2] = {{0}};
    struct record r[2];
    struct packed_aligned p[2];
    offsets(h, l, r, p);
    pointers();
    addresses(p);
    arrays();
    conversions();
    A16 local = 1;
    CHECK((size_t)&local % 16 == 0);
    CHECK((size_t)&global % 16 == 0);
    return 0;
}

// run
