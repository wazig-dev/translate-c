void take(void *p);

static inline void *load(_Atomic(void *) *p) { return *p; }
static inline void *copy(_Atomic(void *) *p) { void *q = *p; return q; }
static inline void pass(_Atomic(void *) *p) { take(*p); }
static inline const char *convert(_Atomic(char *) *p) { return *p; }
extern _Atomic(char *) string;
static inline char deref(void) { return *string; }

void after(void);

// translate
//
// pub extern fn take(p: ?*anyopaque) void;
//
// pub extern fn after() void;
