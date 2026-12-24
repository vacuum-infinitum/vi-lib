# vi-lib

header-only utility library for C17/C23 projects, inspired by [stb](https://github.com/nothings/stb).

## requirements

- **compiler:** GCC or Clang with `-std=gnu17` or `-std=gnu23`
- **platform:** Linux / POSIX (`flockfile`, `realpath`, `clock_nanosleep` (optional, falls back to C11/C17 `timespec_get` & `thrd_sleep`))


## structure

### project tree

```text
vi-lib/
├── vi-lib.h                        # single-header entry point pulling in all modules
│
├── __implementation/               # internal build configuration, self-test harness & runner
│   ├── config.h                    ## resolves implementation and internal test feature toggles
│   ├── static_test.h               ## registers internal compile-time static_assert suites
│   ├── embedded_test.h             ## registers internal runtime ELF-section unit tests
│   ├── embedded_tests_processor.h  ## executes registered embedded tests before main()
│   └── selftest/                   # multi-compiler test matrix runner (GCC & Clang)
│       ├── harness.c               ## instantiates all headers and test suites
│       ├── run.sh                  ## compiles & runs across standards and build modes
│       ├── dockerfile              ## reproducible Debian toolchain image for CI/local runs
│       └── docker_run.sh           ## builds and runs the selftest matrix inside Docker
│
├── compiler.h                      # portable C17/C23 abstractions, type traits & math primitives
├── compiler/                       # attribute wrappers, reflection, bit ops, alignment &
│   └── ...                         # compile-time assertions, limits & diagnostics
│
├── tests/                          # public zero-dependency static & runtime test macros
│   ├── static_test.h               # compile-time static test declaration macro
│   └── embedded_test.h             # section-registered unit test & assertion macros
│
├── memory.h                        # memory management, raw byte operations & typed views
├── memory/
│   ├── allocator.h                 ## overflow-checked heap allocation & object construction
│   ├── operations.h                ## null-safe byte copy, move, set, compare, search & swap
│   ├── view.h                      ## non-owning typed memory slice abstraction (`mem_view`)
│   ├── fixed_arena.h               ## carves one heap allocation into aligned sub-buffers
│   └── growth_policy.h             ## overflow-safe capacity growth strategies
│
├── algorithms.h                    # generic iterator-range algorithms over [begin, end)
├── algorithms/                     # statement-expression traversal, counting, equality &
│   └── ...                         # forward/reverse linear and subsequence search
│
├── containers.h                    # type-safe owning sequence and node containers
├── containers/
│   ├── array/
│   │   └── fluid.h                 ## dynamically growing typed array (`fluid_arr`)
│   │
│   └── list/
│       └── intrusive.h             ## intrusive circular doubly-linked list (`list`)
│
├── string.h                        # NUL-terminated, range-based, view & dynamic strings
├── string/
│   ├── operations.h                ## NUL-terminated string inspection, formatting & parsing
│   ├── range_operations.h          ## delimiter-free operations over [begin, end) char ranges
│   ├── view.h                      ## non-owning string slice abstraction (`str_view_t`)
│   └── fluid.h                     ## owning dynamically growing string (`fluid_str_t`)
│
├── utility.h                       # general-purpose value wrappers and data codecs
├── utility/
│   ├── optional.h                  # nullable value wrapper without heap allocation (`opt`)
│   └── xconverter.h                # hex digit and byte-buffer encoding/decoding
│
├── time.h                          # monotonic/realtime clocks, durations & sleeping
├── time/
│   ├── types.h                     # unit-typed durations and normalized timespec arithmetic
│   ├── clock.h                     # clock timestamp queries and elapsed-time measurement
│   └── sleep.h                     # high-resolution thread sleeping with C11 fallback
│
├── hash.h                          # non-cryptographic and legacy message-digest hashing
├── hash/
│   └── md/                         # streaming & single-shot MD4 and MD5 implementations
│       └── ...
│
├── misc/
│   └── argp.h                      # convenience macros for GNU <argp.h> option tables
│
└── print.h                         # thread-synchronized formatted output to FILE streams
```

### **acyclic layering (bottom → top):**

| layer | modules | dependencies |
| :--- | :--- | :--- |
| **1** | `compiler/` | none |
| **2** | `memory/` · `algorithms/` | `compiler/` |
| **3** | `containers/` · `utility/` | `compiler/`, `memory/` |
| **4** | `string/` | `compiler/`, `memory/` (`view.h`), `algorithms/`, `containers/` (`array/fluid.h`) |
| **5** | `time/` · `hash/` · `misc/` · `print.h` | lower layers only (no mutual dependencies) |


## usage

0. easiest way to start is to clone (or copy) this repository into your project source tree, e.g. `src/vi-lib` or `src/third_party/vi-lib`
1. add `vi-lib`'s parent directory to your include paths (`-I...`)
2. define `VI_LIB_IMPLEMENTATION` in **exactly one** `.c` translation unit before including `<vi-lib/vi-lib.h>`
3. include either `<vi-lib/vi-lib.h>` or individual module headers (e.g., `<vi-lib/containers/array/fluid.h>`) in any other source file
4. enjoy the beauty & simplicity
4. ???
5. profit

## example

the example below allocates parallel `items` and `flags` buffers in a single `fixed_arena_zalloc` call, searches the enabled entries over a `mem_view` via `alg_find_if`, returns the matched item and its index in an `optional`, and formats the result using `str_view_t` and `fluid_str_t`:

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

/* declare named memory-view and optional types for function signatures */
typedef struct_mem_view (item_view, item_t)  item_view_t;
typedef struct_opt      (match_opt, match_t) match_opt_t;

static match_opt_t
find_enabled_even(item_view_t items, u8 const *flags)
{
  /* iterator-range search over [begin, end) binding each pointer to `entry` */
  item_t const *it =
    alg_find_if(mem_view_it_begin(&items), mem_view_it_end(&items),
      entry, {
        usize idx = mem_view_it_index(&items, entry);

        /* implicit return because this is the body of
           a GCC statement expression, not a lambda xd */
        (flags[idx] == ITEM_ENABLED) && ((entry->id % 2) == 0);
      });

  if (it == mem_view_it_end(&items))
    return null_opt_v(match_opt_t);

  return make_opt_v(match_opt_t,
          .index = mem_view_it_index(&items, it),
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

  item_view_t  view  = make_mem_view_v(item_view_t, items, n_items);
  match_opt_t  match = find_enabled_even(view, flags);
  match_t     *found;
  if ((found = opt_try_get(&match))) {
    /* non-owning string view with compile-time literal length & in-place trim */
    str_view_t pfx = make_str_view("  vi-lib  ");
    str_view_trim(&pfx);

    /* dynamically growing fluid string */
    fluid_str_t msg = fluid_str_from("[");
    fluid_str_append_view(&msg, &pfx);
    fluid_str_append_char(&msg, ']');
    fluid_str_append_format(&msg, " matched #%d (%s) at index %zu",
                            found->item.id, found->item.tag, found->index);
    fluid_str_append(&msg, "!");

    pr_outln(fluid_str_pr_fmt, fluid_str_pr_arg(&msg));
    fluid_str_dtor(&msg);
  } else {
    pr_errln("no match found");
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
