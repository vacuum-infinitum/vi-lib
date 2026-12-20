# vi-lib

Header-only utility library for C17/C23 projects, inspired by [stb single-file public domain libraries](https://github.com/nothings/stb).

## Modules

| Header | Description |
| :--- | :--- |
| `compiler.h` | Attributes, diagnostics, `type_of` / `type_of_unqual`, `size_of`, `count_of`, `container_of`, `_Generic` type traits, bit helpers (`bit_ceil`, `bit_floor`, `bit_rotl`, `bit_reverse`), pointer alignment (`align_ptr`), and `constexpr_if` / `constexpr_switch` |
| `containers.h` | Dynamic `array(T)`, intrusive doubly-linked `list(T)`, `optional(T)`, `span(T)`, and `string_view` |
| `algorithms.h` | Iterator-range macros (`alg_find_if`, `alg_rfind_if`, `alg_all_of`, `alg_any_of`, `alg_none_of`, `alg_count_if`, `alg_equal`, `alg_contains`, subrange search) |
| `memory.h` | `setfree`, `memzero`, strict-aliasing-safe `memswap`, power-of-2 growth helpers, and single-allocation `fixed_arena_malloc` |
| `string.h` | `strfmt` / `vstrfmt`, `strcat_fast`, `strstrnul`, bounded `strtoumax_in_range` / `strtoimax_in_range`, and range trimming |
| `utility/` | `open_memstream`-backed `string_builder` and hex converters (`xconverter.h`) |
| `hash.h` | Self-contained `MD4` and `MD5` implementations |
| `time.h` | `clock_nanosleep` wrappers (`nsleep`, `usleep`, `msleep`, `ssleep`) |
| `print.h` | Formatted `stdout` / `stderr` print helpers (`pr_out`, `pr_err`, `pr_outln`, `pr_errln`) |
| `misc/argp.h` | Sentinel and option-group macros for GNU `<argp.h>` |
| `tests/` | Zero-dependency unit tests placed in an `embedded_tests` ELF section and run automatically via `__constructor` |

## Requirements

- **Compiler:** GCC or Clang with `-std=gnu17` or `-std=gnu23` support.
- **Platform:** Linux / POSIX (uses `open_memstream`, `reallocarray`, and `clock_nanosleep`).


## Usage

1. Add `vi-lib`'s parent directory to your compiler include paths (`-I...`) and `#include <vi-lib/vi-lib.h>` (or individual module headers like `<vi-lib/containers/array.h>`).
2. In **exactly one** `.c` translation unit in your project, define `VI_LIB_IMPLEMENTATION` before including `<vi-lib/vi-lib.h>` to instantiate function definitions:

```c
#define VI_LIB_IMPLEMENTATION
#include <vi-lib/vi-lib.h>

typedef struct {
  int         value;
  char const *desc;
} data_t;

typedef struct_array (data_array, data_t) data_array_t;
typedef struct_opt   (data_opt,   data_t) data_opt_t;

static data_opt_t
find_even(data_array_t const *data_arr)
{
  data_t const *it =
    alg_find_if(array_it_begin(data_arr), array_it_end(data_arr),
      entry, {
        (entry->value % 2) == 0;
      });
  if (it != array_it_end(data_arr))
    return make_opt_v(data_opt_t, *it);

  return null_opt_v(data_opt_t);
}

int
main(void)
{
  data_array_t data_arr;
  array_ctor(&data_arr);

  array_emplace_back(&data_arr, .value = 7,  .desc = "seven");
  array_emplace_back(&data_arr, .value = 14, .desc = "fourteen");
  array_emplace_back(&data_arr, .value = 21, .desc = "twenty one");

  data_opt_t maybe_data = find_even(&data_arr);
  data_t    *data;
  if ((data = opt_try_get(&maybe_data)))
    pr_outln("first data with even value: %d - %s", data->value, data->desc);

  struct string_view msg_pfx = make_sv("  vi-lib  ");
  sv_trim(&msg_pfx);

  struct string_builder msg_builder;
  sb_ctor(&msg_builder);
  sb_append(&msg_builder, "[%.*s] data array size = %zu", sv_pr_arg(&msg_pfx), array_size(&data_arr));

  struct string_view msg = sb_view(&msg_builder);
  pr_outln(sv_pr_fmt, sv_pr_arg(&msg));

  sb_dtor(&msg_builder);
  array_dtor(&data_arr);
  return 0;
}
```

### Compile-Time Feature Macros

Define any of these macros before including `<vi-lib/vi-lib.h>` in your implementation file:

| Macro | Effect |
| :--- | :--- |
| `VI_LIB_IMPLEMENTATION` | Instantiates non-inline function definitions for all `vi-lib` modules. |
| `VI_LIB_STATIC_TESTS` | Enables compile-time `static_assert` test suites for type traits and size/count macros. |
| `VI_LIB_IMPLEMENTATION_TESTS` | Registers `vi-lib`'s internal runtime unit tests into the `embedded_tests` ELF section (ignored when `NDEBUG` is defined). |

## License

Licensed under the [MIT License](./LICENSE).
