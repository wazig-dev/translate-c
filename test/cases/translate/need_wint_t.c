#include <stddef.h>
#define __need_wint_t
#include <stddef.h>

wint_t btowc(int c);

// translate
// target=wasm32-wasi
//
// pub const wint_t = c_int;
//
// pub extern fn btowc(c: c_int) wint_t;
