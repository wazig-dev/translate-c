void f(const void *p) {
    __builtin_prefetch(p, 1, 3);
}
#define PREFETCH(p) __builtin_prefetch(p, 0, 3)

// translate
//
// pub export fn f(arg_p: ?*const anyopaque) void {
//     var p = arg_p;
//     _ = &p;
//     __builtin.prefetch(p);
// }
//
// pub inline fn PREFETCH(p: anytype) @TypeOf(__builtin.prefetch(p)) {
//     _ = &p;
//     return __builtin.prefetch(p);
// }
