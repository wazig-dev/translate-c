# Translate-C

A Zig package for translating C code into Zig code, intended to replace
`@cImport` and `zig translate-c`.

This is [wazig](https://github.com/wazig-dev/wazig)'s version of [ziglang/translate-c](https://codeberg.org/ziglang/translate-c). `main` is for Zig 0.17.x. It contains upstream's `zig-0.17.x` branch and extra fixes. It uses [wazig-dev/arocc](https://github.com/wazig-dev/arocc) to parse C.

## Usage

Add `translate-c` to your `build.zig.zon` with this command:

```
$ zig fetch --save git+https://github.com/wazig-dev/translate-c#main
```

Then, within your `build.zig`, write something like this:

```zig
// An abstraction to make using translate-c as simple as possible.
const Translator = @import("translate_c").Translator;

const translate_c = b.dependency("translate_c", .{});

const t: Translator = .init(translate_c, .{
    .c_source_file = b.path("to_translate.h"),
    .target = target,
    // This is the optimization mode of the C code being translated and
    // the resulting Zig code.
    .optimize = optimize,
    // more options go here (see below)
});
// If you want, you can now call methods on `Translator` to add include paths (etc).

// Depend on the translated C code as a Zig module.
some_module.addImport("translated", t.mod);
// ...or, if you want to, just use the output file directly.
const translated_to_zig: LazyPath = t.output_file;
```

For a more complete usage, take a look at the `examples/` directory.

## Options

```zig
/// Should static functions be translated as `pub`.
pub_static: bool,
/// Should function bodies be translated.
func_bodies: bool,
/// Should macro names of literals be preserved.
keep_macro_literals: bool,
/// Should struct fields be default initialized.
default_init: bool,
/// Control when to treat a trailing array as a flexible array member.
/// Mirrors the -fstrict-flex-arrays=<n> compiler flag.
strict_flex_arrays: StrictFlexArraysLevel,

pub const StrictFlexArraysLevel = enum {
    /// Any trailing array member is a flexible array.
    @"0",
    /// Trailing arrays of size 0, 1, or undefined are flexible.
    @"1",
    /// Trailing arrays of size 0 or undefined are flexible (default).
    @"2",
    /// Only trailing arrays of undefined size are flexible.
    @"3",
};
```

## Contributing

Please report problems [here](https://github.com/wazig-dev/translate-c/issues). Upstream does not accept contributions made with LLMs, so do not send it changes from this repository.

Every change to `main` needs a pull request with passing CI:

- **Fixes and other changes:** squash and merge, one fix in each pull request.
- **Merges from upstream:** create a merge commit, never squash. Otherwise Git does not know what was already merged, and the next merge repeats the same conflicts.

A fix for the C parser goes to [wazig-dev/arocc](https://github.com/wazig-dev/arocc) first. Then update the `aro` dependency in `build.zig.zon` here, and add a test.

### Merging from upstream

Nothing is synchronized automatically. To merge a new upstream version:

```sh
git fetch https://codeberg.org/ziglang/translate-c.git zig-0.17.x
git switch -c merge-upstream origin/main
git merge --no-ff FETCH_HEAD
```

If `build.zig.zon` conflicts, keep the `wazig-dev/arocc` URL. If upstream's Aro commit is newer, merge it into `wazig-dev/arocc` first.

The `2.0.0` branch is for projects that already use it. It does not change.
