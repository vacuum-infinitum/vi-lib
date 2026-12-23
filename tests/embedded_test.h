// Copyright (c) 2026 vacuum-infinitum
// SPDX-License-Identifier: MIT
//
// Zero-dependency section-based C17/C23 unit testing framework inspired by `doctest`.
//
// Features:
//  - Self-registering test cases (`declare_embedded_test(module, name)`) placed into
//    a custom `embedded_tests` ELF section and executed automatically before `main()`
//    via `__constructor(102)` when `VI_LIB_IMPLEMENTATION` is instantiated.
//  - Non-fatal (`expect_*`) and fatal (`assert_*`) assertions for boolean conditions,
//    typed equality/inequality (`_Generic` value formatting on mismatch), and raw
//    memory comparisons (`expect_mem_eq`, `expect_mem_eq_n`).
//  - `sigsetjmp` / `siglongjmp` recovery for `assert_*` aborts and `SIGABRT` / `SIGSEGV`
//    crashes without tearing down the rest of the test suite.
//
// Output (written to `stderr`):
//  - Standard `<assert.h>` `assert()` calls inside tests (or library internals) print
//    their native diagnostic directly to `stderr` before `SIGABRT` is caught; the
//    summary table is buffered so raw `stderr` output never interleaves with table rows.
//  - Prints an aligned summary table grouped by module (`PASS` in green, `FAIL` in red)
//    with OSC 8 clickable `file://` source links when `stderr` is a TTY.
//  - Follows the table with a `failures:` section listing each failed check or caught
//    signal (`[N] module::test_name (file:line): check / info`) and a final pass/fail
//    count summary, exiting with `EXIT_FAILURE` (1) if any test failed.
//
// Example:
//  #include <vi-lib/tests/embedded_test.h>
//
//  declare_embedded_test(math, addition)
//  {
//    i32 a = 2;
//    i32 b = 3;
//
//    // Non-fatal checks continue running the test body on failure
//    expect_true(a > 0);
//    expect_false(b == 0);
//    expect_eq(a + b, 5);
//    expect_ne(a, b);
//
//    // Fatal checks abort the current test immediately on failure
//    i32 expected[] = { 2, 3 };
//    i32 actual[]   = { a, b };
//    assert_mem_eq(actual, expected);
//    assert_mem_eq_n(actual, expected, count_of(expected));
//  }

#ifndef __VI_TESTS__EMBEDDED_TEST_H
#define __VI_TESTS__EMBEDDED_TEST_H

#include "../compiler/preprocessor.h"
#include "../compiler/attributes.h"
#include "../compiler/control_flow.h"
#include "../compiler/align_of.h"
#include "../compiler/types.h"
#include "../compiler/assert.h"
#include "../compiler/discard.h"

#include <stdio.h>
#include <string.h>

typedef void (* __embedded_test_fn)(void);

struct __embedded_test {
  char               const *module;
  __embedded_test_fn        function;
  char               const *function_name;
  char               const *source_file_path;
  u32                       source_file_line;
};

#define __embedded_tests_tag \
  embedded_tests

#define __embedded_test_obj_attributes        \
  __aligned(align_of(struct __embedded_test)) \
  __section(STRFY(__embedded_tests_tag))      \
  __used __retain                             \


#define __embedded_test_fn_symbol(__module, __name, __id) \
  PASTE(PASTE(PASTE(__module, _embedded_test_fn_), __name), PASTE(_, __id))

#define __embedded_test_obj_symbol(__module, __name, __id) \
  PASTE(PASTE(PASTE(__module, _embedded_test_), __name), PASTE(_, __id))

#define __declare_embedded_test(__module, __name, __id)                       \
  __unused                                                                    \
  static void                                                                 \
  __embedded_test_fn_symbol(__module, __name, __id)(void);                    \
  \
  static struct __embedded_test                                               \
    __embedded_test_obj_symbol(__module, __name, __id)                        \
    __embedded_test_obj_attributes                                            \
    = {                                                                       \
      .module           = #__module,                                          \
      .function         = &__embedded_test_fn_symbol(__module, __name, __id), \
      .function_name    = #__name,                                            \
      .source_file_path = SRC_LOC_FILE_PATH,                                  \
      .source_file_line = SRC_LOC_FILE_LINE,                                  \
    };                                                                        \
  \
  static void                                                                 \
  __embedded_test_fn_symbol(__module, __name, __id)(void)

#define declare_embedded_test(__module, __name) \
  __declare_embedded_test(__module, __name, __COUNTER__)

#if 1  /*>> failure reporters & abort hooks (implemented in `embedded_tests_processor.h`) */

/* Records a non-fatal check failure for the currently running embedded test
   (increments the failure counter and appends a formatted diagnostic entry
   to the report buffer) without aborting execution of the test body. */
void
__embedded_test_fail(char const *file, u32 line,
                     char const *expr, char const *detail_fmt, ...)
  __format_printf(4, 5);

/* Immediately aborts the currently running embedded test by unwinding via
   `siglongjmp` back to the test runner, allowing subsequent tests to run. */
__noreturn void
__embedded_test_abort(void);

#endif /*<< failure reporters & abort hooks (implemented in `embedded_tests_processor.h`) */

#if 1  /*>> value formatting helpers for `expect_eq` / `assert_eq` */

#define __et_fmt_buf_size 64

static always_inline char const *
__et_fmt_b(char buf[static __et_fmt_buf_size], bool val)
{
  discard(buf);
  return bool2s(val);
}

static always_inline char const *
__et_fmt_c(char buf[static __et_fmt_buf_size], char val)
{
  if (val >= 0x20 && val <= 0x7e)
    snprintf(buf, __et_fmt_buf_size, "'%c' (0x%02x)", val, (unsigned char)(val));
  else
    snprintf(buf, __et_fmt_buf_size, "0x%02x", (unsigned char)(val));
  return buf;
}

static always_inline char const *
__et_fmt_i(char buf[static __et_fmt_buf_size], signed long long int val)
{
  snprintf(buf, __et_fmt_buf_size, "%lld", val);
  return buf;
}

static always_inline char const *
__et_fmt_u(char buf[static __et_fmt_buf_size], unsigned long long int val)
{
  snprintf(buf, __et_fmt_buf_size, "%llu (0x%llx)", val, val);
  return buf;
}

static always_inline char const *
__et_fmt_f(char buf[static __et_fmt_buf_size], long double val)
{
  snprintf(buf, __et_fmt_buf_size, "%Lg", val);
  return buf;
}

static always_inline char const *
__et_fmt_p(char buf[static __et_fmt_buf_size], void const *val)
{
  if (!val)
    return "nullptr";

  snprintf(buf, __et_fmt_buf_size, "%p", val);
  return buf;
}

#if (__STDC_VERSION__ >= 202311L)
static always_inline char const *
__et_fmt_nullptr(char buf[static __et_fmt_buf_size], nullptr_t val)
{
  discard(buf, val);
  return "nullptr";
}
# define __et_fmt_nullptr_arm() nullptr_t: __et_fmt_nullptr,
#else
# define __et_fmt_nullptr_arm()
#endif

#define __et_fmt_val(buf, val) \
  _Generic((val), \
    __et_fmt_nullptr_arm() \
    bool:                   __et_fmt_b, \
    char:                   __et_fmt_c, \
    signed char:            __et_fmt_i, \
    signed short int:       __et_fmt_i, \
    signed int:             __et_fmt_i, \
    signed long int:        __et_fmt_i, \
    signed long long int:   __et_fmt_i, \
    unsigned char:          __et_fmt_u, \
    unsigned short int:     __et_fmt_u, \
    unsigned int:           __et_fmt_u, \
    unsigned long int:      __et_fmt_u, \
    unsigned long long int: __et_fmt_u, \
    float:                  __et_fmt_f, \
    double:                 __et_fmt_f, \
    long double:            __et_fmt_f, \
    default:                __et_fmt_p)((buf), (val))

#endif /*<< value formatting helpers */
#if 1  /*>> single-evaluation `_et_check_*` helpers */

#define _et_check_bool(__cond, cond_str, cond, expected, fatal) \
do {                                                            \
  bool const __cond = !!(cond);                                 \
  if (unlikely(__cond != (expected))) {                         \
    __embedded_test_fail(SRC_LOC_FILE_PATH, SRC_LOC_FILE_LINE,  \
                         cond_str, "expected %s, got %s",       \
                         bool2s(expected), bool2s(__cond));     \
    if (fatal)                                                  \
      __embedded_test_abort();                                  \
  }                                                             \
} while (0)

#define _et_check_cmp(__a, __b, __ba, __bb, a_str, b_str, a, b, op, op_str, fatal) \
do {                                                                               \
  __auto __a = (a);                                                                \
  __auto __b = (b);                                                                \
  if (unlikely(!((__a) op (__b)))) {                                               \
    char __ba[__et_fmt_buf_size];                                                  \
    char __bb[__et_fmt_buf_size];                                                  \
    __embedded_test_fail(SRC_LOC_FILE_PATH, SRC_LOC_FILE_LINE,                     \
                         a_str " " op_str " " b_str, "left = %s, right = %s",      \
                         __et_fmt_val(__ba, __a), __et_fmt_val(__bb, __b));        \
    if (fatal)                                                                     \
      __embedded_test_abort();                                                     \
  }                                                                                \
} while (0)

#define _et_check_mem_eq(__m1, __m2, __sz, m1_str, m2_str, m1, m2, fatal) \
do {                                                                      \
  static_assert(object_size_at(m1) == object_size_at(m2),                 \
                "object size mismatch in mem_eq(); "                      \
                "use expect_mem_eq_n() or assert_mem_eq_n()");            \
  __auto      __m1 = (m1);                                                \
  __auto      __m2 = (m2);                                                \
  usize const __sz = object_size_at(m1);                                  \
  if (unlikely(__sz > 0 && memcmp(__m1, __m2, __sz) != 0)) {              \
    __embedded_test_fail(SRC_LOC_FILE_PATH, SRC_LOC_FILE_LINE,            \
                         "mem_eq(" m1_str ", " m2_str ")",                \
                         "memory mismatch (%zu bytes)", __sz);            \
    if (fatal)                                                            \
      __embedded_test_abort();                                            \
  }                                                                       \
} while (0)

#define _et_check_mem_eq_n(__m1, __m2, __n, m1_str, m2_str, n_str, m1, m2, n, fatal) \
do {                                                                                 \
  __auto      __m1 = (m1);                                                           \
  __auto      __m2 = (m2);                                                           \
  usize const __n  = as_usize(n);                                                    \
  if (unlikely(__n > 0 && memcmp(__m1, __m2, size_of(*__m1) * __n) != 0)) {          \
    __embedded_test_fail(SRC_LOC_FILE_PATH, SRC_LOC_FILE_LINE,                       \
                         "mem_eq_n(" m1_str ", " m2_str ", " n_str ")",              \
                         "memory mismatch (%zu elements)", __n);                     \
    if (fatal)                                                                       \
      __embedded_test_abort();                                                       \
  }                                                                                  \
} while (0)

#endif /*<< single-evaluation `_et_check_*` helpers */
#if 1  /*>> public `expect_*` and `assert_*` assertion macros */

#define expect_fail(expr_str, detail_fmt, ...) \
  __embedded_test_fail(SRC_LOC_FILE_PATH, SRC_LOC_FILE_LINE, \
                       (expr_str), (detail_fmt), ##__VA_ARGS__)

#define assert_fail(expr_str, detail_fmt, ...)      \
do {                                                \
  expect_fail(expr_str, detail_fmt, ##__VA_ARGS__); \
  __embedded_test_abort();                          \
} while (0)

#define expect_true(cond)          _et_check_bool(UNISYM, #cond, cond, true,  false)
#define assert_true(cond)          _et_check_bool(UNISYM, #cond, cond, true,  true)
#define expect_false(cond)         _et_check_bool(UNISYM, #cond, cond, false, false)
#define assert_false(cond)         _et_check_bool(UNISYM, #cond, cond, false, true)
#define expect_eq(a, b)            _et_check_cmp(UNISYM, UNISYM, UNISYM, UNISYM, #a, #b, a, b, ==, "==", false)
#define assert_eq(a, b)            _et_check_cmp(UNISYM, UNISYM, UNISYM, UNISYM, #a, #b, a, b, ==, "==", true)
#define expect_ne(a, b)            _et_check_cmp(UNISYM, UNISYM, UNISYM, UNISYM, #a, #b, a, b, !=, "!=", false)
#define assert_ne(a, b)            _et_check_cmp(UNISYM, UNISYM, UNISYM, UNISYM, #a, #b, a, b, !=, "!=", true)
#define expect_lt(a, b)            _et_check_cmp(UNISYM, UNISYM, UNISYM, UNISYM, #a, #b, a, b, <,  "<",  false)
#define assert_lt(a, b)            _et_check_cmp(UNISYM, UNISYM, UNISYM, UNISYM, #a, #b, a, b, <,  "<",  true)
#define expect_le(a, b)            _et_check_cmp(UNISYM, UNISYM, UNISYM, UNISYM, #a, #b, a, b, <=, "<=", false)
#define assert_le(a, b)            _et_check_cmp(UNISYM, UNISYM, UNISYM, UNISYM, #a, #b, a, b, <=, "<=", true)
#define expect_gt(a, b)            _et_check_cmp(UNISYM, UNISYM, UNISYM, UNISYM, #a, #b, a, b, >,  ">",  false)
#define assert_gt(a, b)            _et_check_cmp(UNISYM, UNISYM, UNISYM, UNISYM, #a, #b, a, b, >,  ">",  true)
#define expect_ge(a, b)            _et_check_cmp(UNISYM, UNISYM, UNISYM, UNISYM, #a, #b, a, b, >=, ">=", false)
#define assert_ge(a, b)            _et_check_cmp(UNISYM, UNISYM, UNISYM, UNISYM, #a, #b, a, b, >=, ">=", true)
#define expect_mem_eq(m1, m2)      _et_check_mem_eq(UNISYM, UNISYM, UNISYM, #m1, #m2, m1, m2, false)
#define assert_mem_eq(m1, m2)      _et_check_mem_eq(UNISYM, UNISYM, UNISYM, #m1, #m2, m1, m2, true)
#define expect_mem_eq_n(m1, m2, n) _et_check_mem_eq_n(UNISYM, UNISYM, UNISYM, #m1, #m2, #n, m1, m2, n, false)
#define assert_mem_eq_n(m1, m2, n) _et_check_mem_eq_n(UNISYM, UNISYM, UNISYM, #m1, #m2, #n, m1, m2, n, true)


#endif /*>> public `expect_*` and `assert_*` assertion macros */
#endif // __VI_TESTS__EMBEDDED_TEST_H
