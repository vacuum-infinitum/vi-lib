// Copyright (c) 2026 vacuum-infinitum
// SPDX-License-Identifier: MIT

#ifndef __VI_STRING_H
#define __VI_STRING_H

#include "memory.h"
#include "algorithms.h"

#include <string.h>
#include <ctype.h>

#define static_strlen(s) \
  (count_of(s) - 1)

#define any_strlen(s)                 \
  constexpr_if(is_bounded_array(s),   \
               object_size_at(s) - 1, \
               strlen(s))

__nodiscard static always_inline bool
strempty(char const *s)
{
  return  s == nullptr
      || *s == '\0';
}

/* Variadic version of `strcat()` that concatenates multiple strings into `dst`
   and returns a pointer to the resulting null terminator instead of `dst` itself.
   Shares the same buffer-size and non-overlapping requirements as `strcat()`. */
char *
__strcat_fast(char *dst, ...);

#define strcat_fast(dst, ...) \
  __strcat_fast((dst), __VA_ARGS__, nullptr)

__nodiscard i32
vfmtlen(char const *fmt, va_list ap)
  __format_printf(1, 0);

__nodiscard i32
fmtlen(char const *fmt, ...)
  __format_printf(1, 2);

__nodiscard char *
vstrfmt(char const *fmt, va_list ap)
  __format_printf(1, 0);

__nodiscard char *
strfmt(char const *fmt, ...)
  __format_printf(1, 2);

/* Behaves like `strstr()`, except on failure it returns a pointer to the
   haystack's null terminator instead of `nullptr` (analogous to `strchrnul()`). */
__nodiscard char const *
__strstrnul(char const *haystack, char const *needle);

#define strstrnul(haystack, needle) \
  invoke_preserve_pointer_cv(__strstrnul, haystack, needle)

__nodiscard i32
strtoumax_in_range(umax *dst, char const *str, i32 base, umax lo, umax hi);

__nodiscard i32
strtoimax_in_range(imax *dst, char const *str, i32 base, imax lo, imax hi);


__nodiscard i32
str_alg_compare(char const *b1, char const *e1,
                char const *b2, char const *e2);

__nodiscard char const *
str_alg_find(char const *b1, char const *e1,
             char const *b2, char const *e2);

__nodiscard char const *
str_alg_rfind(char const *b1, char const *e1,
              char const *b2, char const *e2);

__nodiscard char const *
str_alg_find_any_of(char const *b1, char const *e1,
                    char const *b2, char const *e2);

__nodiscard char const *
str_alg_rfind_any_of(char const *b1, char const *e1,
                     char const *b2, char const *e2);

__nodiscard char const *
str_alg_find_not_of(char const *b1, char const *e1,
                    char const *b2, char const *e2);

__nodiscard char const *
str_alg_rfind_not_of(char const *b1, char const *e1,
                     char const *b2, char const *e2);

#define str_range_ltrim(b, e)                \
({                                           \
  it_next_while(b, e, isspace(as_u8(*(b)))); \
  noop();                                    \
})

#define str_range_rtrim(b, e)                    \
({                                               \
  it_prev_while(e, b, isspace(as_u8(*(e - 1)))); \
  noop();                                        \
})

#define str_range_trim(b, e) \
({                           \
  str_range_ltrim(b, e);     \
  str_range_rtrim(b, e);     \
})

#define str_range_pr_fmt       "%.*s"
#define str_range_pr_arg(b, e) as_i32(it_distance(b, e)), ((char const *)(b))


#include "__implementation/config.h"
#if USE_VI_LIB_IMPLEMENTATION
#include <stdlib.h>
#include <stdio.h>
#include <errno.h>
#include <inttypes.h>

static char *
__vstrcat_fast(char *dst, va_list ap)
{
  va_list        apc;
  char    const *arg;
  usize          arglen;

  va_copy(apc, ap);
  while ((arg = va_arg(apc, char const *))) {
    arglen = strlen(arg);
    mem_copy(dst, arg, arglen + 1);
    dst += arglen;
  }
  va_end(apc);

  return dst;
}

char *
__strcat_fast(char *dst, ...)
{
  va_list  ap;
  char    *ret;

  va_start(ap, dst);
  ret = __vstrcat_fast(dst, ap);
  va_end(ap);

  return ret;
}

i32
vfmtlen(char const *fmt, va_list ap)
{ return vsnprintf(nullptr, 0, fmt, ap); }

i32
fmtlen(char const *fmt, ...)
{
  va_list ap;
  i32 ret;

  va_start(ap, fmt);
  ret = vfmtlen(fmt, ap);
  va_end(ap);

  return ret;
}

char *
vstrfmt(char const *fmt, va_list ap)
{
  va_list  apc;
  char    *ret;
  i32      len;
  usize    ret_size;

  va_copy(apc, ap);
  len = vfmtlen(fmt, apc);
  va_end(apc);
  if (len < 0)
    return nullptr;

  ret_size = as_usize(len) + 1;
  ret = malloc(ret_size);
  if (!ret)
    return nullptr;

  vsnprintf(ret, ret_size, fmt, ap);
  return ret;
}

char *
strfmt(char const *fmt, ...)
{
  va_list  ap;
  char    *ret;

  va_start(ap, fmt);
  ret = vstrfmt(fmt, ap);
  va_end(ap);

  return ret;
}

char const *
__strstrnul(char const *haystack, char const *needle)
{
  char const *h, *n;

  assert(haystack);
  assert(needle);

  if (!*needle)
    return haystack;

  for (; *haystack; ++haystack) {
    h = haystack;
    n = needle;
    while (*h && *n && *h == *n) {
      ++h;
      ++n;
    }

    if (!*n)
      return haystack;
  }

  return haystack;
}

i32
strtoumax_in_range(umax *dst, char const *str, i32 base, umax lo, umax hi)
{
  char *end = nullptr;
  umax  tmp;

  if (!str)
    return -EINVAL;

  errno = 0;
  tmp   = strtoumax(str, &end, base);
  if ((errno == EINVAL) || !(end && end != str && !end[0]))
    return -EINVAL;
  if ((errno == ERANGE) || !(lo <= tmp && tmp <= hi))
    return -ERANGE;

  *dst = tmp;
  return 0;
}

i32
strtoimax_in_range(imax *dst, char const *str, i32 base, imax lo, imax hi)
{
  char *end = nullptr;
  imax  tmp;

  if (!str)
    return -EINVAL;

  errno = 0;
  tmp   = strtoimax(str, &end, base);
  if ((errno == EINVAL) || !(end && end != str && !end[0]))
    return -EINVAL;
  if ((errno == ERANGE) || !(lo <= tmp && tmp <= hi))
    return -ERANGE;

  *dst = tmp;
  return 0;
}

i32
str_alg_compare(char const *b1, char const *e1,
                char const *b2, char const *e2)
{
  isize const s1 = e1 - b1;
  isize const s2 = e2 - b2;
  usize const n  = as_usize(min(s1, s2));

  i32 rc = mem_compare(b1, b2, n);
  if (rc != 0) return rc;
  if (s1 < s2) return -1;
  if (s1 > s2) return  1;
  return 0;
}

char const *
str_alg_find(char const *b1, char const *e1,
             char const *b2, char const *e2)
{
  return alg_find_sub_if(b1, e1, b2, e2,
                         i1, i2, { *i1 == *i2; });
}

char const *
str_alg_rfind(char const *b1, char const *e1,
              char const *b2, char const *e2)
{
  return alg_rfind_sub_if(b1, e1, b2, e2,
                          i1, i2, { *i1 == *i2; });
}

char const *
str_alg_find_any_of(char const *b1, char const *e1,
                    char const *b2, char const *e2)
{
  return alg_find_any_of_if(b1, e1, b2, e2,
                            i1, i2, { *i1 == *i2; });
}

char const *
str_alg_rfind_any_of(char const *b1, char const *e1,
                     char const *b2, char const *e2)
{
  return alg_rfind_any_of_if(b1, e1, b2, e2,
                             i1, i2, { *i1 == *i2; });
}

char const *
str_alg_find_not_of(char const *b1, char const *e1,
                    char const *b2, char const *e2)
{
  return alg_find_not_of_if(b1, e1, b2, e2,
                            i1, i2, { *i1 == *i2; });
}

char const *
str_alg_rfind_not_of(char const *b1, char const *e1,
                     char const *b2, char const *e2)
{
  return alg_rfind_not_of_if(b1, e1, b2, e2,
                             i1, i2, { *i1 == *i2; });
}

#endif // USE_VI_LIB_IMPLEMENTATION
#endif // __VI_STRING_H
