// Copyright (c) 2026 vacuum-infinitum
// SPDX-License-Identifier: MIT

#ifndef __VI_STRING__OPERATIONS_H
#define __VI_STRING__OPERATIONS_H

#include "../compiler.h"
#include "../memory.h"

#include <string.h>

#if 1  /*>> length & emptiness */

#define bounded_str_length(s) \
  (count_of(s) - 1)

__nodiscard static always_inline usize
str_length(char const *s)
{
  return likely(s != nullptr) ? (strlen)(s) : 0;
}

#define generic_str_length(s) \
  constexpr_if(is_bounded_array(s), \
               object_size_at(s) - 1, \
               str_length(s))

__nodiscard static always_inline usize
str_length_n(char const *s, usize n)
{
  if (unlikely(s == nullptr || n == 0))
    return 0;

  char const *end = __mem_find(s, '\0', n);
  return end ? as_usize(end - s) : n;
}

__nodiscard static always_inline bool
str_empty(char const *s)
{
  return s == nullptr
     || *s == '\0';
}

#endif /*<< length & emptiness */

#if 1  /*>> comparison */

__nodiscard static always_inline i32
str_compare(char const *s1, char const *s2)
{
  assert(s1 != nullptr);
  assert(s2 != nullptr);
  return (strcmp)(s1, s2);
}

__nodiscard static always_inline i32
str_compare_n(char const *s1, char const *s2, usize n)
{
  assert(s1 != nullptr || n == 0);
  assert(s2 != nullptr || n == 0);
  return likely(n > 0) ? (strncmp)(s1, s2, n) : 0;
}

__nodiscard static always_inline bool
str_equal(char const *s1, char const *s2)
{
  return str_compare(s1, s2) == 0;
}

__nodiscard static always_inline bool
str_equal_n(char const *s1, char const *s2, usize n)
{
  return str_compare_n(s1, s2, n) == 0;
}

#endif /*<< comparison */

#if 1  /*>> duplication & concatenation */

__nodiscard char *
str_dup(char const *s);

__nodiscard char *
str_dup_n(char const *s, usize n);

/* variadic version of `strcat()` that concatenates multiple strings into `dst`
   and returns a pointer to the resulting null terminator instead of `dst` itself.
   shares the same buffer-size and non-overlapping requirements as `strcat()`. */
char *
__str_append(char *dst, ...);

#define str_append(dst, ...) \
  __str_append((dst), __VA_ARGS__, nullptr)

#endif /*<< duplication & concatenation */

#if 1  /*>> search */

__nodiscard static always_inline char const *
__str_find(char const *s, char ch)
{
  assert(s != nullptr);
  return (strchr)(s, as_u8(ch));
}

__nodiscard char const *
__str_find_n(char const *s, char ch, usize n);

__nodiscard static always_inline char const *
__str_rfind(char const *s, char ch)
{
  assert(s != nullptr);
  return (strrchr)(s, as_u8(ch));
}

__nodiscard char const *
__str_rfind_n(char const *s, char ch, usize n);

__nodiscard char const *
__str_find_nul(char const *s, char ch);

__nodiscard static always_inline char const *
__str_find_sub(char const *s, char const *substr)
{
  assert(s != nullptr);
  assert(substr != nullptr);
  return (strstr)(s, substr);
}

__nodiscard char const *
__str_find_sub_n(char const *s, char const *substr, usize n);

__nodiscard char const *
__str_rfind_sub(char const *s, char const *substr);

__nodiscard char const *
__str_rfind_sub_n(char const *s, char const *substr, usize n);

__nodiscard char const *
__str_find_sub_nul(char const *s, char const *substr);

__nodiscard char const *
__str_find_any_of(char const *s, char const *accept);

__nodiscard char const *
__str_find_any_of_n(char const *s, char const *accept, usize n);

__nodiscard char const *
__str_rfind_any_of(char const *s, char const *accept);

__nodiscard char const *
__str_rfind_any_of_n(char const *s, char const *accept, usize n);

__nodiscard char const *
__str_find_not_of(char const *s, char const *reject);

__nodiscard char const *
__str_find_not_of_n(char const *s, char const *reject, usize n);

__nodiscard char const *
__str_rfind_not_of(char const *s, char const *reject);

__nodiscard char const *
__str_rfind_not_of_n(char const *s, char const *reject, usize n);

#define str_find(s, ch)                  invoke_preserve_pointer_cv(__str_find,           s, ch)
#define str_find_n(s, ch, n)             invoke_preserve_pointer_cv(__str_find_n,         s, ch, n)
#define str_rfind(s, ch)                 invoke_preserve_pointer_cv(__str_rfind,          s, ch)
#define str_rfind_n(s, ch, n)            invoke_preserve_pointer_cv(__str_rfind_n,        s, ch, n)
#define str_find_nul(s, ch)              invoke_preserve_pointer_cv(__str_find_nul,       s, ch)

#define str_find_sub(s, substr)          invoke_preserve_pointer_cv(__str_find_sub,       s, substr)
#define str_find_sub_n(s, substr, n)     invoke_preserve_pointer_cv(__str_find_sub_n,     s, substr, n)
#define str_rfind_sub(s, substr)         invoke_preserve_pointer_cv(__str_rfind_sub,      s, substr)
#define str_rfind_sub_n(s, substr, n)    invoke_preserve_pointer_cv(__str_rfind_sub_n,    s, substr, n)
#define str_find_sub_nul(s, substr)      invoke_preserve_pointer_cv(__str_find_sub_nul,   s, substr)

#define str_find_any_of(s, accept)       invoke_preserve_pointer_cv(__str_find_any_of,    s, accept)
#define str_find_any_of_n(s, accept, n)  invoke_preserve_pointer_cv(__str_find_any_of_n,  s, accept, n)
#define str_rfind_any_of(s, accept)      invoke_preserve_pointer_cv(__str_rfind_any_of,   s, accept)
#define str_rfind_any_of_n(s, accept, n) invoke_preserve_pointer_cv(__str_rfind_any_of_n, s, accept, n)

#define str_find_not_of(s, reject)       invoke_preserve_pointer_cv(__str_find_not_of,    s, reject)
#define str_find_not_of_n(s, reject, n)  invoke_preserve_pointer_cv(__str_find_not_of_n,  s, reject, n)
#define str_rfind_not_of(s, reject)      invoke_preserve_pointer_cv(__str_rfind_not_of,   s, reject)
#define str_rfind_not_of_n(s, reject, n) invoke_preserve_pointer_cv(__str_rfind_not_of_n, s, reject, n)

#endif /*<< search */

#if 1  /*>> formatting */

__nodiscard i32
vformat_length(char const *fmt, va_list ap)
  __format_printf(1, 0);

__nodiscard i32
format_length(char const *fmt, ...)
  __format_printf(1, 2);

__nodiscard char *
str_vformat(char const *fmt, va_list ap)
  __format_printf(1, 0);

__nodiscard char *
str_format(char const *fmt, ...)
  __format_printf(1, 2);

#endif /*<< formatting */

#if 1  /*>> parsing */

__nodiscard i32
str_to_umax_in_range(char const *s, i32 base, umax lo, umax hi, umax *out);

__nodiscard i32
str_to_imax_in_range(char const *s, i32 base, imax lo, imax hi, imax *out);

#endif /*<< parsing */

#include "../__implementation/config.h"
#if USE_VI_LIB_IMPLEMENTATION
#include "range_operations.h"

#include <stdlib.h>
#include <stdio.h>
#include <errno.h>
#include <inttypes.h>

#if 1  /*>> duplication & concatenation */

char *
str_dup(char const *s)
{
  if (!s)
    return nullptr;

  usize const len = str_length(s);
  char       *dst = mem_alloc(len + 1);
  if (!dst)
    return nullptr;

  return mem_copy(dst, s, len + 1);
}

char *
str_dup_n(char const *s, usize n)
{
  if (!s)
    return nullptr;

  usize const len = str_length_n(s, n);
  char       *dst = mem_alloc(len + 1);
  if (!dst)
    return nullptr;

  if (len > 0)
    mem_copy(dst, s, len);
  dst[len] = '\0';
  return dst;
}

static char *
__str_vappend(char *dst, va_list ap)
{
  va_list     apc;
  char const *arg;
  usize       arglen;

  assert(dst != nullptr);

  va_copy(apc, ap);
  while ((arg = va_arg(apc, char const *))) {
    arglen = str_length(arg);
    mem_copy(dst, arg, arglen + 1);
    dst += arglen;
  }
  va_end(apc);

  return dst;
}

char *
__str_append(char *dst, ...)
{
  va_list  ap;
  char    *ret;

  va_start(ap, dst);
  ret = __str_vappend(dst, ap);
  va_end(ap);

  return ret;
}

#endif /*<< duplication & concatenation */

#if 1  /*>> search */

char const *
__str_find_n(char const *s, char ch, usize n)
{
  assert(s != nullptr || n == 0);
  if (unlikely(n == 0))
    return nullptr;

  usize const  len = str_length_n(s, n);
  char  const *hit = __mem_find(s, as_u8(ch), len);
  if (hit)
    return hit;

  return (ch == '\0' && len < n) ? (s + len) : nullptr;
}

char const *
__str_rfind_n(char const *s, char ch, usize n)
{
  assert(s != nullptr || n == 0);
  if (unlikely(n == 0))
    return nullptr;

  usize const len = str_length_n(s, n);
  if (ch == '\0')
    return (len < n) ? (s + len) : nullptr;

  return __mem_rfind(s, as_u8(ch), len);
}

char const *
__str_find_nul(char const *s, char ch)
{
  assert(s != nullptr);
#if defined(_GNU_SOURCE)
  return (strchrnul)(s, as_u8(ch));
#else
  for (; *s != '\0' && *s != ch; ++s)
    noop();
  return s;
#endif
}

char const *
__str_find_sub_n(char const *s, char const *substr, usize n)
{
  assert(s != nullptr || n == 0);
  assert(substr != nullptr);
  if (unlikely(n == 0))
    return nullptr;

  usize const s_len   = str_length_n(s, n);
  usize const sub_len = str_length(substr);
  if (sub_len == 0)
    return s;

  char const *s_end = s + s_len;
  char const *hit   = __str_range_find_sub(s, s_end, substr, substr + sub_len);
  return (hit != s_end) ? hit : nullptr;
}

char const *
__str_rfind_sub_n(char const *s, char const *substr, usize n)
{
  assert(s != nullptr || n == 0);
  assert(substr != nullptr);
  if (unlikely(n == 0))
    return nullptr;

  usize const s_len   = str_length_n(s, n);
  usize const sub_len = str_length(substr);
  char const *s_end   = s + s_len;
  if (sub_len == 0)
    return s_end;

  char const *hit = __str_range_rfind_sub(s, s_end, substr, substr + sub_len);
  return (hit != s_end) ? hit : nullptr;
}

char const *
__str_rfind_sub(char const *s, char const *substr)
{
  assert(s != nullptr);
  return __str_rfind_sub_n(s, substr, str_length(s));
}

char const *
__str_find_sub_nul(char const *s, char const *substr)
{
  assert(s != nullptr);
  assert(substr != nullptr);

  if (!*substr)
    return s;

  for (; *s; ++s) {
    char const *h   = s;
    char const *sub = substr;
    while (*h && *sub && *h == *sub) {
      ++h;
      ++sub;
    }

    if (!*sub)
      return s;
  }

  return s;
}

char const *
__str_find_any_of(char const *s, char const *accept)
{
  assert(s != nullptr);
  assert(accept != nullptr);

  usize const idx = (strcspn)(s, accept);
  return (s[idx] != '\0') ? (s + idx) : nullptr;
}

char const *
__str_find_any_of_n(char const *s, char const *accept, usize n)
{
  assert(s != nullptr || n == 0);
  assert(accept != nullptr);
  if (unlikely(n == 0))
    return nullptr;

  usize const s_len   = str_length_n(s, n);
  usize const acc_len = str_length(accept);
  if (s_len == 0 || acc_len == 0)
    return nullptr;

  char const *s_end = s + s_len;
  char const *hit   = __str_range_find_any_of(s, s_end, accept, accept + acc_len);
  return (hit != s_end) ? hit : nullptr;
}

char const *
__str_rfind_any_of_n(char const *s, char const *accept, usize n)
{
  assert(s != nullptr || n == 0);
  assert(accept != nullptr);
  if (unlikely(n == 0))
    return nullptr;

  usize const s_len   = str_length_n(s, n);
  usize const acc_len = str_length(accept);
  if (s_len == 0 || acc_len == 0)
    return nullptr;

  char const *s_end = s + s_len;
  char const *hit   = __str_range_rfind_any_of(s, s_end, accept, accept + acc_len);
  return (hit != s_end) ? hit : nullptr;
}

char const *
__str_rfind_any_of(char const *s, char const *accept)
{
  assert(s != nullptr);
  return __str_rfind_any_of_n(s, accept, str_length(s));
}

char const *
__str_find_not_of(char const *s, char const *reject)
{
  assert(s != nullptr);
  assert(reject != nullptr);

  usize const idx = (strspn)(s, reject);
  return (s[idx] != '\0') ? (s + idx) : nullptr;
}

char const *
__str_find_not_of_n(char const *s, char const *reject, usize n)
{
  assert(s != nullptr || n == 0);
  assert(reject != nullptr);
  if (unlikely(n == 0))
    return nullptr;

  usize const s_len   = str_length_n(s, n);
  usize const rej_len = str_length(reject);
  if (s_len == 0)
    return nullptr;
  if (rej_len == 0)
    return s;

  char const *s_end = s + s_len;
  char const *hit   = __str_range_find_not_of(s, s_end, reject, reject + rej_len);
  return (hit != s_end) ? hit : nullptr;
}

char const *
__str_rfind_not_of_n(char const *s, char const *reject, usize n)
{
  assert(s != nullptr || n == 0);
  assert(reject != nullptr);
  if (unlikely(n == 0))
    return nullptr;

  usize const s_len   = str_length_n(s, n);
  usize const rej_len = str_length(reject);
  if (s_len == 0)
    return nullptr;
  if (rej_len == 0)
    return s + s_len - 1;

  char const *s_end = s + s_len;
  char const *hit   = __str_range_rfind_not_of(s, s_end, reject, reject + rej_len);
  return (hit != s_end) ? hit : nullptr;
}

char const *
__str_rfind_not_of(char const *s, char const *reject)
{
  assert(s != nullptr);
  return __str_rfind_not_of_n(s, reject, str_length(s));
}

#endif /*<< search */

#if 1  /*>> formatting */

i32
vformat_length(char const *fmt, va_list ap)
{
  assert(fmt != nullptr);
  return vsnprintf(nullptr, 0, fmt, ap);
}

i32
format_length(char const *fmt, ...)
{
  va_list ap;
  i32     ret;

  va_start(ap, fmt);
  ret = vformat_length(fmt, ap);
  va_end(ap);

  return ret;
}

char *
str_vformat(char const *fmt, va_list ap)
{
  va_list  apc;
  char    *ret;
  i32      len;
  usize    ret_size;

  assert(fmt != nullptr);

  va_copy(apc, ap);
  len = vformat_length(fmt, apc);
  va_end(apc);
  if (len < 0)
    return nullptr;

  ret_size = as_usize(len) + 1;
  if (!mem_alloc_n_at(&ret, ret_size))
    return nullptr;

  vsnprintf(ret, ret_size, fmt, ap);
  return ret;
}

char *
str_format(char const *fmt, ...)
{
  va_list  ap;
  char    *ret;

  va_start(ap, fmt);
  ret = str_vformat(fmt, ap);
  va_end(ap);

  return ret;
}

#endif /*<< formatting */

#if 1  /*>> parsing */

i32
str_to_umax_in_range(char const *s, i32 base, umax lo, umax hi, umax *out)
{
  char *end = nullptr;
  umax  tmp;

  if (!s || !out)
    return -EINVAL;

  errno = 0;
  tmp   = strtoumax(s, &end, base);
  if ((errno == EINVAL) || !(end && end != s && !end[0]))
    return -EINVAL;
  if ((errno == ERANGE) || !(lo <= tmp && tmp <= hi))
    return -ERANGE;

  *out = tmp;
  return 0;
}

i32
str_to_imax_in_range(char const *s, i32 base, imax lo, imax hi, imax *out)
{
  char *end = nullptr;
  imax  tmp;

  if (!s || !out)
    return -EINVAL;

  errno = 0;
  tmp   = strtoimax(s, &end, base);
  if ((errno == EINVAL) || !(end && end != s && !end[0]))
    return -EINVAL;
  if ((errno == ERANGE) || !(lo <= tmp && tmp <= hi))
    return -ERANGE;

  *out = tmp;
  return 0;
}

#endif /*<< parsing */

#if USE_VI_LIB_IMPLEMENTATION_EMBEDDED_TESTS
#include "../__implementation/embedded_test.h"

declare_implementation_embedded_test(str_length_and_empty)
{
  char const            arr[] = "hello";
  char const * volatile ptr   = arr;

  /* `bounded_str_length` & `generic_str_length` */
  static_assert(bounded_str_length(arr) == 5, "");
  static_assert(generic_str_length(arr) == 5, "");
  expect_eq(bounded_str_length(arr), 5u);
  expect_eq(generic_str_length(arr), 5u);
  expect_eq(generic_str_length(ptr), 5u);

  /* `str_length` */
  expect_eq(str_length(nullptr), 0u);
  expect_eq(str_length(""),      0u);
  expect_eq(str_length(arr),     5u);

  /* `str_length_n` */
  expect_eq(str_length_n(nullptr, 5), 0u);
  expect_eq(str_length_n(arr,     0), 0u);
  expect_eq(str_length_n(arr,     3), 3u);
  expect_eq(str_length_n(arr,     5), 5u);

  /* don't test on arr because it'll hit -Werror=stringop-overread */
  expect_eq(str_length_n(ptr,    10), 5u);

  /* `str_empty` */
  expect_true(str_empty(nullptr));
  expect_true(str_empty(""));
  expect_false(str_empty(arr));
}

declare_implementation_embedded_test(str_comparison)
{
  /* `str_compare` & `str_equal` */
  expect_eq(str_compare("abc", "abc"), 0);
  expect_lt(str_compare("abc", "abd"), 0);
  expect_gt(str_compare("abd", "abc"), 0);
  expect_lt(str_compare("ab",  "abc"), 0);
  expect_gt(str_compare("abc", "ab"),  0);

  expect_true(str_equal("hello", "hello"));
  expect_false(str_equal("hello", "world"));

  /* `str_compare_n` & `str_equal_n` */
  expect_eq(str_compare_n(nullptr, nullptr, 0), 0);
  expect_eq(str_compare_n("abc",   "xyz",   0), 0);
  expect_eq(str_compare_n("abcdef", "abcxyz", 3), 0);
  expect_lt(str_compare_n("abcdef", "abcxyz", 4), 0);
  expect_gt(str_compare_n("abcxyz", "abcdef", 4), 0);

  expect_true(str_equal_n(nullptr, nullptr, 0));
  expect_true(str_equal_n("prefix_a", "prefix_b", 7));
  expect_false(str_equal_n("prefix_a", "prefix_b", 8));
}

declare_implementation_embedded_test(str_duplication_and_concatenation)
{
  /* `str_dup` */
  expect_eq(str_dup(nullptr), nullptr);

  char *empty_dup = str_dup("");
  assert_ne(empty_dup, nullptr);
  expect_true(str_empty(empty_dup));
  mem_free(empty_dup);

  char const *orig = "vi-lib";
  char       *dup  = str_dup(orig);
  assert_ne(dup, nullptr);
  expect_ne(dup, orig);
  expect_true(str_equal(dup, orig));
  mem_free(dup);

  /* `str_dup_n` */
  expect_eq(str_dup_n(nullptr, 5), nullptr);

  char *zero_dup = str_dup_n(orig, 0);
  assert_ne(zero_dup, nullptr);
  expect_true(str_empty(zero_dup));
  mem_free(zero_dup);

  char *part_dup = str_dup_n(orig, 2);
  assert_ne(part_dup, nullptr);
  expect_true(str_equal(part_dup, "vi"));
  mem_free(part_dup);

  char *over_dup = str_dup_n(orig, 32);
  assert_ne(over_dup, nullptr);
  expect_true(str_equal(over_dup, orig));
  mem_free(over_dup);

  /* `str_append` */
  char  buf[32] = {0};
  char *end     = str_append(buf, "hello", "", " ", "world", "!");
  expect_eq(end, buf + 12);
  expect_eq(*end, '\0');
  expect_true(str_equal(buf, "hello world!"));
}

declare_implementation_embedded_test(str_search)
{
  char const *c_buf = "abracadabra";

  /* `__str_find`, `__str_find_n`, `__str_rfind`, `__str_rfind_n`, `__str_find_nul` */
  expect_eq(__str_find(c_buf, 'r'),  c_buf + 2);
  expect_eq(__str_find(c_buf, '\0'), c_buf + 11);
  expect_eq(__str_find(c_buf, 'z'),  nullptr);

  expect_eq(__str_find_n(nullptr, 'a', 0),   nullptr);
  expect_eq(__str_find_n(c_buf,   'a', 0),   nullptr);
  expect_eq(__str_find_n(c_buf,   'r', 2),   nullptr);
  expect_eq(__str_find_n(c_buf,   'r', 3),   c_buf + 2);
  expect_eq(__str_find_n(c_buf,   '\0', 11), nullptr);
  expect_eq(__str_find_n(c_buf,   '\0', 12), c_buf + 11);

  expect_eq(__str_rfind(c_buf, 'a'),  c_buf + 10);
  expect_eq(__str_rfind(c_buf, '\0'), c_buf + 11);
  expect_eq(__str_rfind(c_buf, 'z'),  nullptr);

  expect_eq(__str_rfind_n(nullptr, 'a', 0),   nullptr);
  expect_eq(__str_rfind_n(c_buf,   'a', 0),   nullptr);
  expect_eq(__str_rfind_n(c_buf,   'a', 5),   c_buf + 3);
  expect_eq(__str_rfind_n(c_buf,   '\0', 11), nullptr);
  expect_eq(__str_rfind_n(c_buf,   '\0', 12), c_buf + 11);

  expect_eq(__str_find_nul(c_buf, 'c'), c_buf + 4);
  expect_eq(__str_find_nul(c_buf, 'z'), c_buf + 11);

  /* `__str_find_sub`, `__str_find_sub_n`, `__str_rfind_sub`, `__str_rfind_sub_n`, `__str_find_sub_nul` */
  expect_eq(__str_find_sub(c_buf, "bra"), c_buf + 1);
  expect_eq(__str_find_sub(c_buf, ""),    c_buf);
  expect_eq(__str_find_sub(c_buf, "xyz"), nullptr);

  expect_eq(__str_find_sub_n(nullptr, "a",   0), nullptr);
  expect_eq(__str_find_sub_n(c_buf,   "bra", 0), nullptr);
  expect_eq(__str_find_sub_n(c_buf,   "bra", 3), nullptr);
  expect_eq(__str_find_sub_n(c_buf,   "bra", 4), c_buf + 1);
  expect_eq(__str_find_sub_n(c_buf,   "",    3), c_buf);

  expect_eq(__str_rfind_sub(c_buf, "bra"), c_buf + 8);
  expect_eq(__str_rfind_sub(c_buf, ""),    c_buf + 11);
  expect_eq(__str_rfind_sub(c_buf, "xyz"), nullptr);

  expect_eq(__str_rfind_sub_n(nullptr, "a",   0), nullptr);
  expect_eq(__str_rfind_sub_n(c_buf,   "bra", 0), nullptr);
  expect_eq(__str_rfind_sub_n(c_buf,   "bra", 8), c_buf + 1);
  expect_eq(__str_rfind_sub_n(c_buf,   "",    5), c_buf + 5);

  expect_eq(__str_find_sub_nul(c_buf, "cad"), c_buf + 4);
  expect_eq(__str_find_sub_nul(c_buf, ""),    c_buf);
  expect_eq(__str_find_sub_nul(c_buf, "xyz"), c_buf + 11);

  /* `__str_find_any_of`, `__str_find_any_of_n`, `__str_rfind_any_of`, `__str_rfind_any_of_n` */
  expect_eq(__str_find_any_of(c_buf, "cd"), c_buf + 4);
  expect_eq(__str_find_any_of(c_buf, "xy"), nullptr);
  expect_eq(__str_find_any_of(c_buf, ""),   nullptr);

  expect_eq(__str_find_any_of_n(nullptr, "a",  0), nullptr);
  expect_eq(__str_find_any_of_n(c_buf,   "cd", 4), nullptr);
  expect_eq(__str_find_any_of_n(c_buf,   "cd", 5), c_buf + 4);

  expect_eq(__str_rfind_any_of(c_buf, "cd"), c_buf + 6);
  expect_eq(__str_rfind_any_of(c_buf, "xy"), nullptr);
  expect_eq(__str_rfind_any_of(c_buf, ""),   nullptr);

  expect_eq(__str_rfind_any_of_n(nullptr, "a",  0), nullptr);
  expect_eq(__str_rfind_any_of_n(c_buf,   "cd", 5), c_buf + 4);

  /* `__str_find_not_of`, `__str_find_not_of_n`, `__str_rfind_not_of`, `__str_rfind_not_of_n` */
  expect_eq(__str_find_not_of(c_buf, "abr"),   c_buf + 4);
  expect_eq(__str_find_not_of(c_buf, "abrcd"), nullptr);
  expect_eq(__str_find_not_of(c_buf, ""),      c_buf);

  expect_eq(__str_find_not_of_n(nullptr, "a",   0), nullptr);
  expect_eq(__str_find_not_of_n(c_buf,   "abr", 4), nullptr);
  expect_eq(__str_find_not_of_n(c_buf,   "abr", 5), c_buf + 4);
  expect_eq(__str_find_not_of_n(c_buf,   "",    4), c_buf);

  expect_eq(__str_rfind_not_of(c_buf, "abr"),   c_buf + 6);
  expect_eq(__str_rfind_not_of(c_buf, "abrcd"), nullptr);
  expect_eq(__str_rfind_not_of(c_buf, ""),      c_buf + 10);

  expect_eq(__str_rfind_not_of_n(nullptr, "a",   0), nullptr);
  expect_eq(__str_rfind_not_of_n(c_buf,   "abr", 5), c_buf + 4);
  expect_eq(__str_rfind_not_of_n(c_buf,   "",    5), c_buf + 4);
}

static i32
__test_vformat_length_wrap(char const *fmt, ...)
{
  va_list ap;
  va_start(ap, fmt);
  i32 len = vformat_length(fmt, ap);
  va_end(ap);
  return len;
}

static char *
__test_str_vformat_wrap(char const *fmt, ...)
{
  va_list ap;
  va_start(ap, fmt);
  char *s = str_vformat(fmt, ap);
  va_end(ap);
  return s;
}

declare_implementation_embedded_test(str_formatting)
{
 /* `format_length` & `vformat_length` */
  expect_eq(format_length("%s", ""), 0);
  expect_eq(format_length("%s-%d", "item", 42), 7);
  expect_eq(__test_vformat_length_wrap("%04x", 0xab), 4);

  /* `str_format` & `str_vformat` */
  char *empty = str_format("%s", "");
  assert_ne(empty, nullptr);
  expect_true(str_empty(empty));
  mem_free(empty);

  char *s1 = str_format("%s #%d (%s)", "node", 7, "ok");
  assert_ne(s1, nullptr);
  expect_true(str_equal(s1, "node #7 (ok)"));
  mem_free(s1);

  char *s2 = __test_str_vformat_wrap("%u+%u=%u", 2u, 3u, 5u);
  assert_ne(s2, nullptr);
  expect_true(str_equal(s2, "2+3=5"));
  mem_free(s2);
}

declare_implementation_embedded_test(str_parsing)
{
  umax uval = 0;
  imax ival = 0;

  /* `str_to_umax_in_range` */
  expect_eq(str_to_umax_in_range("0", 10, 0, 100, &uval), 0);
  expect_eq(uval, 0ull);

  expect_eq(str_to_umax_in_range("42", 10, 10, 42, &uval), 0);
  expect_eq(uval, 42ull);

  expect_eq(str_to_umax_in_range("0xff", 0, 0, 255, &uval), 0);
  expect_eq(uval, 255ull);

  expect_eq(str_to_umax_in_range("101", 10, 0, 100, &uval),                                   -ERANGE);
  expect_eq(str_to_umax_in_range("9", 10, 10, 100, &uval),                                    -ERANGE);
  expect_eq(str_to_umax_in_range("99999999999999999999999999999", 10, 0, UINTMAX_MAX, &uval), -ERANGE);

  expect_eq(str_to_umax_in_range(nullptr, 10, 0, 100, &uval), -EINVAL);
  expect_eq(str_to_umax_in_range("42", 10, 0, 100, nullptr),  -EINVAL);
  expect_eq(str_to_umax_in_range("", 10, 0, 100, &uval),      -EINVAL);
  expect_eq(str_to_umax_in_range("42abc", 10, 0, 100, &uval), -EINVAL);
  expect_eq(str_to_umax_in_range("42", 1, 0, 100, &uval),     -EINVAL);

  /* `str_to_imax_in_range` */
  expect_eq(str_to_imax_in_range("-42", 10, -42, 42, &ival), 0);
  expect_eq(ival, -42ll);

  expect_eq(str_to_imax_in_range("+100", 10, -100, 100, &ival), 0);
  expect_eq(ival, 100ll);

  expect_eq(str_to_imax_in_range("-43", 10, -42, 42, &ival),                                           -ERANGE);
  expect_eq(str_to_imax_in_range("43", 10, -42, 42, &ival),                                            -ERANGE);
  expect_eq(str_to_imax_in_range("-99999999999999999999999999999", 10, INTMAX_MIN, INTMAX_MAX, &ival), -ERANGE);

  expect_eq(str_to_imax_in_range(nullptr, 10, -10, 10, &ival),  -EINVAL);
  expect_eq(str_to_imax_in_range("1", 10, -10, 10, nullptr),    -EINVAL);
  expect_eq(str_to_imax_in_range("", 10, -10, 10, &ival),       -EINVAL);
  expect_eq(str_to_imax_in_range("-12x", 10, -100, 100, &ival), -EINVAL);
  expect_eq(str_to_imax_in_range("10", 37, -100, 100, &ival),   -EINVAL);
}

#endif // USE_VI_LIB_IMPLEMENTATION_EMBEDDED_TESTS
#endif // USE_VI_LIB_IMPLEMENTATION
#endif // __VI_STRING__OPERATIONS_H
