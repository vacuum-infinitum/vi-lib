# vi-lib

header-only utility library for C17/C23 projects, inspired by [stb](https://github.com/nothings/stb).

## requirements

- **compiler:** GCC or Clang with `-std=gnu17` or `-std=gnu23`
- **platform:** Linux / POSIX (`open_memstream`, `__fsetlocking`; `clock_nanosleep` (optional, falls back to C11/C17 `timespec_get` & `thrd_sleep`))

## structure

```text
vi-lib/
├── vi-lib.h                          # umbrella header pulling in all modules
├── __implementation/
│   ├── config.h                      # feature toggles (implementation & test macros)
│   ├── embedded_test.h               # declare_implementation_embedded_test(...) wrapper
│   ├── embedded_tests_processor.h    # __constructor(102) ELF-section test runner
│   ├── static_test.h                 # declare_implementation_static_test(...) wrapper
│   └── selftest/                     # self-test matrix runner & Docker toolchain wrapper
│       ├── dockerfile                # debian:sid-slim image with GCC, Clang, compiler-rt & libc6-dev
│       ├── harness.c                 # bare translation unit instantiating static & embedded test suites
│       ├── run.sh                    # builds & runs the parallel compiler/standard/mode test matrix
│       └── docker_run.sh             # builds the Docker image on demand and executes run.sh inside it
│
├── compiler.h                        # umbrella header for compiler abstractions, reflection, type traits & math primitives
├── compiler/                         # type_of, size_of, align_of, count_of, member_of, type_class, type_traits, bit, align, minmax, etc.
│   └── ...
│
├── memory.h                          # umbrella header for memory management & raw byte operations
├── memory/
│   ├── allocator.h                   # overridable typed allocators & constructors (mem_alloc*, mem_zalloc*, mem_make*, mem_free*)
│   ├── operations.h                  # safe memory primitives (mem_copy/move/set/compare/find/rfind/zero/equal/dup/swap)
│   ├── fixed_arena.h                 # single-allocation aligned sub-buffer arena (fixed_arena_alloc/zalloc)
│   └── growth_policy.h               # capacity growth policies (exact, cacheline, page, 1.5x, pow2)
│
├── containers.h                      # generic type-safe containers & views
├── containers/                       # array.h, list.h, optional.h, span.h, string_view.h
│   └── ...
│
├── algorithms.h                      # iterator-range search & predicate macros
├── algorithms/                       # for_each, count, equal, find*, rfind*, all_of, any_of, none_of, contains*
│   └── ...
│
├── string.h                          # strfmt/vstrfmt, strcat_fast, cv-preserving strstrnul, bounded integer parsing, range trim
│
├── time.h                            # umbrella header for time conversions, clock queries & sleep helpers
├── time/
│   ├── types.h                       # time_spec_t, time_unit_*_t, resolution conversions & normalized time_spec arithmetic
│   ├── clock.h                       # clock_now/elapsed & monotonic/realtime timestamp helpers
│   └── sleep.h                       # clock_sleep* & time_sleep* wrappers (POSIX clock_nanosleep, or fallback to C17/C23 thrd_sleep)
│
├── print.h                           # formatted stdout/stderr helpers (pr_out, pr_err, pr_outln, pr_errln)
│
├── utility.h                         # higher-level helpers
├── utility/                          # string_builder.h (open_memstream-backed), xconverter.h (hex encoding/decoding)
│   └── ...
│
├── hash.h                            # cryptographic digests
├── hash/
│   └── md/                           # md4.h, md5.h
│
├── misc/
│   └── argp.h                        # sentinel and option-group macros for GNU <argp.h>
│
└── tests/                            # zero-dependency compile-time & ELF-section runtime test macros
    ├── static_test.h                 # declare_static_test(...) compile-time static_assert suites
    └── embedded_test.h               # declare_embedded_test(module, ...) + expect_* / assert_* macros
```

## usage

0. easiest way to start is to clone (or copy) this repository into your project source tree, e.g. `src/vi-lib` or `src/third_party/vi-lib`
1. add `vi-lib`'s parent directory to your include paths (`-I...`)
2. define `VI_LIB_IMPLEMENTATION` in **exactly one** `.c` translation unit before including `<vi-lib/vi-lib.h>`
3. include either `<vi-lib/vi-lib.h>` or individual module headers (e.g., `<vi-lib/containers/array.h>`) in any other source file
4. enjoy the beauty & simplicity
4. ???
5. profit

## example

the example below allocates parallel `items` and `flags` buffers in a single `fixed_arena_zalloc` call, searches the enabled entries over a `span` via `alg_find_if`, returns the matched item and its index in an `optional`, and formats the result using `string_view` and `string_builder`:

```c
#define VI_LIB_IMPLEMENTATION
#include <vi-lib/vi-lib.h>

enum {
  ITEM_DISABLED = 0,
  ITEM_ENABLED  = 1,
};

typedef struct {
  i32         id;
  char const *tag;
} item_t;

typedef struct {
  usize  index;
  item_t item;
} match_t;

/* declare named span and optional types for function signatures */
typedef struct_span (item_span, item_t)  item_span_t;
typedef struct_opt  (match_opt, match_t) match_opt_t;

static match_opt_t
find_enabled_even(item_span_t items, u8 const *flags)
{
  /* iterator-range search over [begin, end) binding each pointer to `entry` */
  item_t const *it =
    alg_find_if(span_it_begin(&items), span_it_end(&items),
      entry, {
        usize idx = span_it_index(&items, entry);

        /* implicit return because this is the body of
           a GCC statement expression, not a lambda xd */
        (flags[idx] == ITEM_ENABLED) && ((entry->id % 2) == 0);
      });

  if (it == span_it_end(&items))
    return null_opt_v(match_opt_t);

  return make_opt_v(match_opt_t,
          .index = span_it_index(&items, it),
          .item  = *it);
}

int
main(void)
{
  usize  const  n_items = 3;
  item_t       *items   = nullptr;
  u8           *flags   = nullptr;

  /* carve one zero-initialized heap block into aligned parallel SoA buffers */
  void *arena = fixed_arena_zalloc(
    fixed_arena_group(item_t, { &items, n_items }),
    fixed_arena_group(u8,     { &flags, n_items }));
  if (!arena)
    return 1;

  /* initialize objects in place via compound literals */
  make_at(&items[0], .id = 7,  .tag = "seven");
  make_at(&items[1], .id = 14, .tag = "fourteen");
  make_at(&items[2], .id = 21, .tag = "twenty-one");

  flags[1] = ITEM_ENABLED;

  item_span_t  view  = make_span_v(item_span_t, items, n_items);
  match_opt_t  match = find_enabled_even(view, flags);
  match_t     *found;
  if ((found = opt_try_get(&match))) {
    /* non-owning string view with compile-time literal length & in-place trim */
    struct string_view pfx = make_sv("  vi-lib  ");
    sv_trim(&pfx);

    /* dynamically growing open_memstream-backed string builder */
    struct string_builder sb;
    discard(sb_ctor(&sb));
    discard(sb_append(&sb, "[" sv_pr_fmt "] matched #%d (%s) at index %zu",
                      sv_pr_arg(&pfx), found->item.id, found->item.tag, found->index));

    struct string_view msg = sb_view(&sb);
    pr_outln(sv_pr_fmt, sv_pr_arg(&msg));
    sb_dtor(&sb);
  }

  mem_free(arena);
  return 0;
}
```

## feature macros

define any of these before including `<vi-lib/vi-lib.h>` in your implementation file:

```c
#define VI_LIB_IMPLEMENTATION                // instantiate non-inline function definitions for all modules
#define VI_LIB_IMPLEMENTATION_STATIC_TESTS   // enable internal compile-time static_assert suites
#define VI_LIB_IMPLEMENTATION_EMBEDDED_TESTS // register internal ELF-section runtime unit tests
```

## custom embedded tests

you can register your own runtime unit tests into the same `embedded_tests` ELF section (executed automatically before `main` via `__constructor(102)` when `VI_LIB_IMPLEMENTATION` is defined):

| | |
| -- | -- |
| **non-fatal checks (`expect_*`)** | log a failure and continue executing the rest of the test |
| **fatal checks (`assert_*`)** | log a failure and immediately abort the current test via `siglongjmp` |
| **crash isolation** | `SIGABRT` (including standard `<assert.h>` `assert()` calls) and `SIGSEGV` signals inside a test are caught so remaining tests still run |
| **summary & exit status** | prints an aligned module-grouped table (`PASS` / `FAIL`) followed by a `failures:` report to `stderr`, and exits with `EXIT_FAILURE` (`1`) if any test fails |

```c
#include <vi-lib/tests/embedded_test.h>

declare_embedded_test(my_module, arithmetic)
{
  i32 a = 2;
  i32 b = 3;

  // boolean checks
  expect_true(a > 0);
  expect_false(b == 0);
  assert_true(a < b);
  assert_false(a == b);

  // typed equality / inequality (_Generic formats mismatched values automatically)
  expect_eq(a + b, 5);
  expect_ne(a, b);
  assert_eq(a * b, 6);
  assert_ne(a - b, 0);

  // raw memory comparisons
  u8 expected[] = { 1, 2, 3, 4 };
  u8 actual[]   = { 1, 2, 3, 4 };
  expect_mem_eq(actual, expected);
  assert_mem_eq_n(actual, expected, count_of(expected));

  // custom formatted failures
  if (a + b != 5) {
    expect_fail("a + b == 5", "unexpected sum: %d", a + b);
  }
}
```

## license

[MIT](./LICENSE)
