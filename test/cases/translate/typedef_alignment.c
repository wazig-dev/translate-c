typedef unsigned int __attribute__((aligned(16))) A16;
typedef unsigned int __attribute__((aligned(1))) U32;

struct high { char a; A16 b; char c; };
struct low { char a; U32 b; };
struct __attribute__((packed, aligned(4))) packed_aligned { char a; int b; };

extern A16 var;
void take(const unsigned *p);
void f(const U32 *p) { take(p); }
unsigned read(const void *p) { return *(const U32 *)p; }
void g(struct low *p) { take(&p->b); }

// translate
// target=x86_64-linux
//
// pub const struct_high = extern struct {
//     a: u8 align(16),
//     b: A16 align(16),
//     c: u8,
// };
//
// pub const struct_low = extern struct {
//     a: u8 align(1),
//     b: U32 align(1),
//     pub const g = __root.g;
// };
//
// pub const struct_packed_aligned = extern struct {
//     a: u8 align(4),
//     b: c_int align(1),
// };
//
// pub extern var @"var": A16 align(16);
//
// pub export fn f(arg_p: [*c]const U32) void {
//     var p = arg_p;
//     _ = &p;
//     take(p);
// }
//
// pub export fn read(arg_p: ?*const anyopaque) c_uint {
//     var p = arg_p;
//     _ = &p;
//     return @as([*c]align(1) const U32, @ptrCast(@alignCast(p))).*;
// }
//
// pub export fn g(arg_p: [*c]struct_low) void {
//     var p = arg_p;
//     _ = &p;
//     take(@as([*c]U32, @alignCast(&p.*.b)));
// }
