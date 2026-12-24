// Copyright (c) 2026 vacuum-infinitum
// SPDX-License-Identifier: MIT

#ifndef __VI_STRING__RANGE_OPERATIONS_H
#define __VI_STRING__RANGE_OPERATIONS_H

#include "../compiler.h"
#include "../memory.h"
#include "../algorithms/iterator.h"

#include <ctype.h>

#if 1  /*>> comparison */

__nodiscard i32
str_range_compare(char const *b1, char const *e1,
                  char const *b2, char const *e2);

#endif /*<< comparison */

#if 1  /*>> search */

__nodiscard char const *
__str_range_find(char const *b, char const *e, char ch);

__nodiscard char const *
__str_range_rfind(char const *b, char const *e, char ch);

__nodiscard char const *
__str_range_find_sub(char const *b1, char const *e1,
                     char const *b2, char const *e2);

__nodiscard char const *
__str_range_rfind_sub(char const *b1, char const *e1,
                      char const *b2, char const *e2);

__nodiscard char const *
__str_range_find_any_of(char const *b1, char const *e1,
                        char const *b2, char const *e2);

__nodiscard char const *
__str_range_rfind_any_of(char const *b1, char const *e1,
                         char const *b2, char const *e2);

__nodiscard char const *
__str_range_find_not_of(char const *b1, char const *e1,
                        char const *b2, char const *e2);

__nodiscard char const *
__str_range_rfind_not_of(char const *b1, char const *e1,
                         char const *b2, char const *e2);

#define str_range_find(b, e, ch)               invoke_preserve_pointer_cv(__str_range_find,         b, e, ch)
#define str_range_rfind(b, e, ch)              invoke_preserve_pointer_cv(__str_range_rfind,        b, e, ch)
#define str_range_find_sub(b1, e1, b2, e2)     invoke_preserve_pointer_cv(__str_range_find_sub,     b1, e1, b2, e2)
#define str_range_rfind_sub(b1, e1, b2, e2)    invoke_preserve_pointer_cv(__str_range_rfind_sub,    b1, e1, b2, e2)
#define str_range_find_any_of(b1, e1, b2, e2)  invoke_preserve_pointer_cv(__str_range_find_any_of,  b1, e1, b2, e2)
#define str_range_rfind_any_of(b1, e1, b2, e2) invoke_preserve_pointer_cv(__str_range_rfind_any_of, b1, e1, b2, e2)
#define str_range_find_not_of(b1, e1, b2, e2)  invoke_preserve_pointer_cv(__str_range_find_not_of,  b1, e1, b2, e2)
#define str_range_rfind_not_of(b1, e1, b2, e2) invoke_preserve_pointer_cv(__str_range_rfind_not_of, b1, e1, b2, e2)

#endif /*<< search */

#if 1  /*>> trimming */

void
__str_range_ltrim_const(char const **b, char const *e);

void
__str_range_rtrim_const(char const *b, char const **e);

static always_inline void
__str_range_ltrim(char **b, char const *e)
{
  assert(b != nullptr);
  char const *tmp = *b;
  __str_range_ltrim_const(&tmp, e);
  *b = as(char *, tmp);
}

static always_inline void
__str_range_rtrim(char const *b, char **e)
{
  assert(e != nullptr);
  char const *tmp = *e;
  __str_range_rtrim_const(b, &tmp);
  *e = as(char *, tmp);
}

static always_inline void
__str_range_trim_const(char const **b, char const **e)
{
  assert(e != nullptr);
  __str_range_ltrim_const(b, *e);
  __str_range_rtrim_const(*b, e);
}

static always_inline void
__str_range_trim(char **b, char **e)
{
  assert(e != nullptr);
  __str_range_ltrim(b, *e);
  __str_range_rtrim(*b, e);
}

#define str_range_ltrim(b, e) \
  _Generic((b), \
    char **:       __str_range_ltrim, \
    char const **: __str_range_ltrim_const)((b), (e))

#define str_range_rtrim(b, e) \
  _Generic((e), \
    char **:       __str_range_rtrim, \
    char const **: __str_range_rtrim_const)((b), (e))

#define str_range_trim(b, e) \
  _Generic((b), \
    char **:       __str_range_trim, \
    char const **: __str_range_trim_const)((b), (e))

#endif /*<< trimming */

#if 1  /*>> formatting */

#define _str_range_pr_arg(__d, b, e)       \
({                                         \
  isize const __d = it_distance((b), (e)); \
  assert(__d >= 0);                        \
  assert(__d <= __INT_MAX__);              \
  as_i32(__d);                             \
}), ((char const *)(b))

#define str_range_pr_fmt         "%.*s"
#define str_range_pr_arg(b, e)   _str_range_pr_arg(UNISYM, b, e)

#endif /*<< formatting */

#include "../__implementation/config.h"
#if USE_VI_LIB_IMPLEMENTATION

static always_inline void
__str_bitset_build(u64 table[static 4], char const *b, char const *e)
{
  table[0] = 0;
  table[1] = 0;
  table[2] = 0;
  table[3] = 0;

  for (; b != e; ++b) {
    u8 const c = as_u8(*b);
    table[c >> 6] |= (u64_c(1) << (c & 63));
  }
}

static always_inline bool
__str_bitset_test(u64 const table[static 4], char ch)
{
  u8 const c = as_u8(ch);
  return ((table[c >> 6] >> (c & 63)) & 1) != 0;
}

#if 1  /*>> comparison */

i32
str_range_compare(char const *b1, char const *e1,
                  char const *b2, char const *e2)
{
  assert(b1 <= e1);
  assert(b2 <= e2);

  isize const s1 = it_distance(b1, e1);
  isize const s2 = it_distance(b2, e2);
  usize const n  = as_usize(min(s1, s2));

  i32 rc = mem_compare(b1, b2, n);
  if (rc != 0) return rc;
  if (s1 < s2) return -1;
  if (s1 > s2) return  1;
  return 0;
}

#endif /*<< comparison */

#if 1  /*>> search */


char const *
__str_range_find(char const *b, char const *e, char ch)
{
  assert(b <= e);
  char const *hit = __mem_find(b, as_u8(ch), as_usize(it_distance(b, e)));
  return hit ? hit : e;
}

char const *
__str_range_rfind(char const *b, char const *e, char ch)
{
  assert(b <= e);
  char const *hit = __mem_rfind(b, as_u8(ch), as_usize(it_distance(b, e)));
  return hit ? hit : e;
}

char const *
__str_range_find_sub(char const *b1, char const *e1,
                     char const *b2, char const *e2)
{
  assert(b1 <= e1);
  assert(b2 <= e2);

  usize const n1 = as_usize(it_distance(b1, e1));
  usize const n2 = as_usize(it_distance(b2, e2));

  if (n2 == 0)
    return b1;
  if (n1 < n2)
    return e1;
  if (n2 == 1)
    return __str_range_find(b1, e1, *b2);

  u8          const first = as_u8(*b2);
  char const *const last  = e1 - (n2 - 1);
  char const       *cur   = b1;

  while (cur < last) {
    cur = __mem_find(cur, first, as_usize(last - cur));
    if (!cur)
      return e1;
    if (mem_equal_n(cur + 1, b2 + 1, n2 - 1))
      return cur;
    ++cur;
  }

  return e1;
}

char const *
__str_range_rfind_sub(char const *b1, char const *e1,
                      char const *b2, char const *e2)
{
  assert(b1 <= e1);
  assert(b2 <= e2);

  usize const n1 = as_usize(it_distance(b1, e1));
  usize const n2 = as_usize(it_distance(b2, e2));

  if (n2 == 0)
    return e1;
  if (n1 < n2)
    return e1;
  if (n2 == 1)
    return __str_range_rfind(b1, e1, *b2);

  u8          const first = as_u8(*b2);
  char const       *limit = e1 - (n2 - 1);

  while (limit > b1) {
    char const *hit = __mem_rfind(b1, first, as_usize(limit - b1));
    if (!hit)
      return e1;
    if (mem_equal_n(hit + 1, b2 + 1, n2 - 1))
      return hit;
    limit = hit;
  }

  return e1;
}

char const *
__str_range_find_any_of(char const *b1, char const *e1,
                        char const *b2, char const *e2)
{
  assert(b1 <= e1);
  assert(b2 <= e2);

  if (b1 == e1 || b2 == e2)
    return e1;

  u64 table[4];
  __str_bitset_build(table, b2, e2);

  for (char const *p = b1; p != e1; ++p) {
    if (__str_bitset_test(table, *p))
      return p;
  }

  return e1;
}

char const *
__str_range_rfind_any_of(char const *b1, char const *e1,
                         char const *b2, char const *e2)
{
  assert(b1 <= e1);
  assert(b2 <= e2);

  if (b1 == e1 || b2 == e2)
    return e1;

  u64 table[4];
  __str_bitset_build(table, b2, e2);

  for (char const *p = e1; p != b1; ) {
    --p;
    if (__str_bitset_test(table, *p))
      return p;
  }

  return e1;
}

char const *
__str_range_find_not_of(char const *b1, char const *e1,
                        char const *b2, char const *e2)
{
  assert(b1 <= e1);
  assert(b2 <= e2);

  if (b1 == e1)
    return e1;
  if (b2 == e2)
    return b1;

  u64 table[4];
  __str_bitset_build(table, b2, e2);

  for (char const *p = b1; p != e1; ++p) {
    if (!__str_bitset_test(table, *p))
      return p;
  }

  return e1;
}

char const *
__str_range_rfind_not_of(char const *b1, char const *e1,
                         char const *b2, char const *e2)
{
  assert(b1 <= e1);
  assert(b2 <= e2);

  if (b1 == e1)
    return e1;
  if (b2 == e2)
    return e1 - 1;

  u64 table[4];
  __str_bitset_build(table, b2, e2);

  for (char const *p = e1; p != b1; ) {
    --p;
    if (!__str_bitset_test(table, *p))
      return p;
  }

  return e1;
}

#endif /*<< search */

#if 1  /*>> trimming */

void
__str_range_ltrim_const(char const **b, char const *e)
{
  assert(b != nullptr);
  assert(*b <= e);
  it_next_while(*b, e, isspace(as_u8(**b)));
}

void
__str_range_rtrim_const(char const *b, char const **e)
{
  assert(e != nullptr);
  assert(b <= *e);
  it_prev_while(*e, b, isspace(as_u8(*(*e - 1))));
}

#endif /*<< trimming */

#if USE_VI_LIB_IMPLEMENTATION_EMBEDDED_TESTS
#include "../__implementation/embedded_test.h"

declare_implementation_embedded_test(str_range)
{
  char const *c_buf = "abracadabra";
  char const *b = c_buf;
  char const *e = c_buf + 11;

  /* `str_range_compare` */
  expect_eq(str_range_compare(nullptr, nullptr, nullptr, nullptr), 0);
  expect_eq(str_range_compare(b, b + 3, b + 7, b + 10), 0);
  expect_lt(str_range_compare(b, b + 2, b, b + 3), 0);
  expect_gt(str_range_compare(b, b + 3, b, b + 2), 0);
  expect_lt(str_range_compare(b + 1, b + 4, b + 4, b + 7), 0);

  /* `__str_range_find` & `__str_range_rfind` */
  expect_eq(__str_range_find(nullptr, nullptr, 'a'), nullptr);
  expect_eq(__str_range_find(b, e, 'r'), b + 2);
  expect_eq(__str_range_find(b, e, 'z'), e);

  expect_eq(__str_range_rfind(nullptr, nullptr, 'a'), nullptr);
  expect_eq(__str_range_rfind(b, e, 'a'), b + 10);
  expect_eq(__str_range_rfind(b, e, 'z'), e);

  /* `__str_range_find_sub` & `__str_range_rfind_sub` */
  char const *sub = "bra";
  expect_eq(__str_range_find_sub(nullptr, nullptr, sub, sub + 3), nullptr);
  expect_eq(__str_range_find_sub(b, e, nullptr, nullptr), b);
  expect_eq(__str_range_find_sub(b, e, sub, sub + 3), b + 1);
  expect_eq(__str_range_find_sub(b, e, sub, sub + 1), b + 1);
  expect_eq(__str_range_find_sub(b, b + 3, sub, sub + 3), b + 3);

  expect_eq(__str_range_rfind_sub(nullptr, nullptr, sub, sub + 3), nullptr);
  expect_eq(__str_range_rfind_sub(b, e, nullptr, nullptr), e);
  expect_eq(__str_range_rfind_sub(b, e, sub, sub + 3), b + 8);
  expect_eq(__str_range_rfind_sub(b, e, sub, sub + 1), b + 8);
  expect_eq(__str_range_rfind_sub(b, b + 3, sub, sub + 3), b + 3);

  /* `__str_range_find_any_of` & `__str_range_rfind_any_of` */
  char const *set = "cd";
  expect_eq(__str_range_find_any_of(nullptr, nullptr, set, set + 2), nullptr);
  expect_eq(__str_range_find_any_of(b, e, nullptr, nullptr), e);
  expect_eq(__str_range_find_any_of(b, e, set, set + 2), b + 4);
  expect_eq(__str_range_find_any_of(b, b + 4, set, set + 2), b + 4);

  expect_eq(__str_range_rfind_any_of(nullptr, nullptr, set, set + 2), nullptr);
  expect_eq(__str_range_rfind_any_of(b, e, nullptr, nullptr), e);
  expect_eq(__str_range_rfind_any_of(b, e, set, set + 2), b + 6);
  expect_eq(__str_range_rfind_any_of(b, b + 4, set, set + 2), b + 4);

  /* `__str_range_find_not_of` & `__str_range_rfind_not_of` */
  char const *rej = "abr";
  expect_eq(__str_range_find_not_of(nullptr, nullptr, rej, rej + 3), nullptr);
  expect_eq(__str_range_find_not_of(b, e, nullptr, nullptr), b);
  expect_eq(__str_range_find_not_of(b, e, rej, rej + 3), b + 4);
  expect_eq(__str_range_find_not_of(b, b + 4, rej, rej + 3), b + 4);

  expect_eq(__str_range_rfind_not_of(nullptr, nullptr, rej, rej + 3), nullptr);
  expect_eq(__str_range_rfind_not_of(b, e, nullptr, nullptr), e - 1);
  expect_eq(__str_range_rfind_not_of(b, e, rej, rej + 3), b + 6);
  expect_eq(__str_range_rfind_not_of(b, b + 4, rej, rej + 3), b + 4);

  /* `str_range_ltrim`, `str_range_rtrim`, `str_range_trim` & `str_range_pr_*` */
  char const *ws = " \t\n  vi-lib \r\n ";
  char const *tb = ws;
  char const *te = ws + 15;

  str_range_ltrim(&tb, te);
  expect_eq(tb, ws + 5);
  expect_eq(te, ws + 15);

  str_range_rtrim(tb, &te);
  expect_eq(tb, ws + 5);
  expect_eq(te, ws + 11);

  char const *all_ws = " \t\n ";
  char const *wb = all_ws;
  char const *we = all_ws + 4;
  str_range_trim(&wb, &we);
  expect_eq(wb, we);

  char fmt_buf[16] = {0};
  snprintf(fmt_buf, size_of(fmt_buf), str_range_pr_fmt, str_range_pr_arg(tb, te));
  expect_true(mem_equal_n(fmt_buf, "vi-lib", 7));
}

#endif // USE_VI_LIB_IMPLEMENTATION_EMBEDDED_TESTS
#endif // USE_VI_LIB_IMPLEMENTATION
#endif // __VI_STRING__RANGE_OPERATIONS_H
