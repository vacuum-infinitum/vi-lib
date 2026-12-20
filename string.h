// Copyright (c) 2026 vacuum-infinitum
// SPDX-License-Identifier: MIT

#ifndef __VI_STRING_H
#define __VI_STRING_H

#include "memory.h"
#include "algorithms.h"
#include <string.h>
#include <ctype.h>

#define __static_strlen(s) \
  (__count_of_static_array(s) - 1)

#define static_strlen(s) \
  (__static_strlen(s) + __enforce_static_array(s))

#define xstrlen(s)                 \
  constexpr_if(is_static_array(s), \
               __static_strlen(s), \
               strlen(s))

static __always_inline bool
strempty(char const *s)
{
  return  s == nullptr
      || *s == '\0';
}

/* This is a modified version of `strcat()`, that returns a pointer to
   null byte of the `dst` after concatenation instead of `dst` itself.
   It also allows to pass multiple strings to concatenate.
   Otherwise it expects from user the same things as `strcat()`. */
char *
__strcat_fast(char *dst, ...);

#define strcat_fast(dst, ...) \
  __strcat_fast((dst), __VA_ARGS__, nullptr)

__extern_inline ssize_t
vfmtlen(char const *fmt, va_list ap)
  __format_printf(1, 0);

ssize_t
fmtlen(char const *fmt, ...)
  __format_printf(1, 2);

char *
vstrfmt(char const *fmt, va_list ap)
  __format_printf(1, 0);

char *
strfmt(char const *fmt, ...)
  __format_printf(1, 2);

/* This is a modified version of `strstr()`, that on failure
   returns a pointer to null byte of the haystack instead of nullptr.
   Exactly like `strchrnul()` does. */
char const *
strstrnul(char const *haystack, char const *needle);

int
strtoumax_in_range(umax *dst, char const *str, int base, umax min, umax max);

int
strtoimax_in_range(imax *dst, char const *str, int base, imax min, imax max);


int
str_alg_compare(char const *b1, char const *e1,
                char const *b2, char const *e2);

char const *
str_alg_find(char const *b1, char const *e1,
             char const *b2, char const *e2);

char const *
str_alg_rfind(char const *b1, char const *e1,
              char const *b2, char const *e2);

char const *
str_alg_find_any_of(char const *b1, char const *e1,
                    char const *b2, char const *e2);

char const *
str_alg_rfind_any_of(char const *b1, char const *e1,
                     char const *b2, char const *e2);

char const *
str_alg_find_not_of(char const *b1, char const *e1,
                    char const *b2, char const *e2);

char const *
str_alg_rfind_not_of(char const *b1, char const *e1,
                     char const *b2, char const *e2);

#define str_range_ltrim(b, e)         \
({                                    \
  it_next_while(b, e, isspace(*(b))); \
  noop();                             \
})

#define str_range_rtrim(b, e)             \
({                                        \
  it_prev_while(e, b, isspace(*(e - 1))); \
  noop();                                 \
})

#define str_range_trim(b, e) \
({                           \
  str_range_ltrim(b, e);     \
  str_range_rtrim(b, e);     \
})

#define str_range_pr_fmt       "%.*s"
#define str_range_pr_arg(b, e) (int)(it_distance(b, e)), ((char *)(b))


#include "__implementation_config.h"
#if USE_VI_LIB_IMPLEMENTATION
#include "algorithms.h"
#include <stdlib.h>
#include <stdio.h>
#include <errno.h>
#include <inttypes.h>

static char *
__vstrcat_fast(char *dst, va_list ap)
{
  va_list     apc;
  char const *arg;
  size_t      arglen;

  va_copy(apc, ap);
  while ((arg = va_arg(apc, char const *))) {
    arglen = strlen(arg);
    memcpy(dst, arg, arglen + 1);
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

ssize_t
vfmtlen(char const *fmt, va_list ap)
{
  return vsnprintf(nullptr, 0, fmt, ap);
}

ssize_t
fmtlen(char const *fmt, ...)
{
  va_list ap;
  ssize_t ret;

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
  ssize_t  len;
  size_t   ret_size;

  va_copy(apc, ap);
  len = vfmtlen(fmt, apc);
  va_end(apc);
  if (len < 0)
    return nullptr;

  ret_size = (size_t)(len) + 1;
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
strstrnul(char const *trg, char const *key)
{
  const char *tmp_r, *tmp_t, *tmp_k;

  while (*trg) {
    tmp_r =
    tmp_t = trg;
    tmp_k = key;
    while (*tmp_t && *tmp_k && *tmp_t == *tmp_k)
      ++tmp_t, ++tmp_k;

    if (!*tmp_k)
      return tmp_r;

    ++trg;
  }
  return trg;
}

int
strtoumax_in_range(umax *dst, char const *str, int base, umax min, umax max)
{
  char *end = nullptr;
  umax  tmp;

  if (!str)
    return -EINVAL;

  errno = 0;
  tmp   = strtoumax(str, &end, base);
  if ((errno == EINVAL) || !(end && end != str && !end[0]))
    return -EINVAL;
  if ((errno == ERANGE) || !(min <= tmp && tmp <= max))
    return -ERANGE;

  *dst = tmp;
  return 0;
}

int
strtoimax_in_range(imax *dst, char const *str, int base, imax min, imax max)
{
  char *end = nullptr;
  imax  tmp;

  if (!str)
    return -EINVAL;

  errno = 0;
  tmp   = strtoimax(str, &end, base);
  if ((errno == EINVAL) || !(end && end != str && !end[0]))
    return -EINVAL;
  if ((errno == ERANGE) || !(min <= tmp && tmp <= max))
    return -ERANGE;

  *dst = tmp;
  return 0;
}

int
str_alg_compare(char const *b1, char const *e1,
                char const *b2, char const *e2)
{
  ptrdiff_t const s1 = e1 - b1;
  ptrdiff_t const s2 = e2 - b2;

  int rc = memcmp(b1, b2, min(s1, s2));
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
