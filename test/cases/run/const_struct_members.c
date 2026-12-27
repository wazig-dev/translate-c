#include <stdlib.h>
#include <string.h>

struct inner { unsigned char bytes[4]; };
struct S {
    int x;
    unsigned char bytes[4];
    int matrix[2][3];
    struct inner in[2];
    struct { int y; int nested[2]; };
};
static const int constant[2][3] = {{1, 2, 3}, {4, 5, 6}};

static int sum(const int *p, int n) { return n ? *p + sum(p + 1, n - 1) : 0; }
static int row(const int (*p)[3], int i) { return sum(p[i], 3); }

static int check(const struct S *s, const struct S copy) {
    unsigned char out[4];
    memcpy(out, s->bytes, 4);
    if (memcmp(out, copy.bytes, 4) != 0) return 1;
    memcpy(out, (*s).in[1].bytes, 4);
    if (memcmp(out, s->in[1].bytes, 4) != 0) return 2;
    if (sum(s->nested, 2) + sum(&s->y, 1) + sum(&s->x, 1) != 10) return 3;
    if (row(s->matrix, 1) + row(constant, 1) != 30) return 4;
    const int (*p)[3] = &s->matrix[1];
    if ((*p)[2] != s->matrix[1][2]) return 5;
    return 0;
}

// Casts between pointers to arrays with different qualifiers.
static int (*strip(const int (*p)[3]))[3] { return (int (*)[3])p; }
static int casts(int (*m)[3], const int (*p)[3], volatile int (*v)[3]) {
    const void *c = p;
    p = m;
    (*strip(p))[0] = 8;
    return (*m)[0] + (*(int (*)[3])v)[0] + (*(const int (*)[3])c)[1];
}

static int check_volatile(volatile struct S *s) {
    volatile int *p = s->nested;
    p[0] = 7;
    s->x += 1;
    return s->nested[0] + s->x;
}

int main(void) {
    struct S s = {1, {1, 2, 3, 4}, {{1, 2, 3}, {4, 5, 6}}, {{{5}}, {{6, 7}}}, {2, {3, 4}}};
    if (check(&s, s) != 0) abort();
    if (check_volatile(&s) != 9) abort();
    if (casts(s.matrix, constant, s.matrix) != 18) abort();
    return 0;
}

// run
