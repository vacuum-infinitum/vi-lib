#ifndef __VI_STRING_H
#define __VI_STRING_H

#include "vi-types.h"
#include "vi-compiler.h"

#include <string.h>
#include <stdio.h>  /* vsnprintf, snprintf */

static __always_inline size_t
vi_str_len(char const *str)
{
  return strlen(str);
}

static __always_inline size_t
vi_str_size(char const *str)
{
  return vi_str_len(str) + /* null */ 1;
}

void *
vi_mem_dup(void const *src, size_t size);

static __always_inline char *
vi_str_dup(char const *str)
{
  return str ? (char *)(vi_mem_dup(str, vi_str_size(str))) : vi_null(char);
}

/* This is a modified version of `strcat()`, that returns a pointer to
   null byte of the dst after concatenation instead of dst itself.
   Otherwise it expects from user the same things as `strcat()`. */
char *
vi_str_cat(char *dst, ...);

#define vi_str_cat_safe(dst, ...) \
  vi_str_cat((dst), __VA_ARGS__, NULL)

__extern_always_inline ssize_t
vi_fmt_vlen(char const *fmt, va_list ap)
  __format_printf(1, 0);

__extern_always_inline ssize_t
vi_fmt_vsize(char const *fmt, va_list ap)
  __format_printf(1, 0);

ssize_t
vi_fmt_len(char const *fmt, ...)
  __format_printf(1, 2);

ssize_t
vi_fmt_size(char const *fmt, ...)
  __format_printf(1, 2);

char *
vi_str_vfmt(char const *fmt, va_list ap)
  __format_printf(1, 0);

char *
vi_str_fmt(char const *fmt, ...)
  __format_printf(1, 2);

/* This is a modified version of `strstr()`, that on failure
   returns a pointer to null byte of the haystack instead of NULL. */
char const *
vi_str_str(char const *haystack, char const *needle);

#define vi_str_for_each_substr(target, sub0, subN, delim, delim_len) \
  for ((sub0) = (target),                                            \
       (subN) = vi_str_str((sub0), delim);                           \
       (sub0);                                                       \
       (sub0) = *(subN) ? ((subN) + delim_len) : NULL,               \
       (sub0) ? (subN = vi_str_str(sub0, delim)) : NULL)

static __always_inline bool
vi_str_eq(char const *l, char const *r)
{
  return !strcmp(l, r);
}

static __always_inline bool
vi_str_eq_bound(char const *l, char const *r, size_t size)
{
  return !strncmp(l, r, size);
}

#if defined(VI_LIB_IMPLEMENTATION) || defined(VI_STRING_IMPLEMENTATION)
#include <stdlib.h>

void *
vi_mem_dup(void const *src, size_t size)
{
  void *ret;

  if (!src)
    return NULL;

  ret = malloc(size);
  if (!ret)
    return NULL;

  ret = memcpy(ret, src, size);
  return ret;
}

static char *
vi_str_vcat(char *dst, va_list ap)
{
  va_list     apc;
  char const *arg;
  size_t      arg_len;

  va_copy(apc, ap);
  while ((arg = va_arg(apc, char const *))) {
    arg_len = vi_str_len(arg);
    memcpy(dst, arg, arg_len + /* null */ 1);
    dst += arg_len;
  }
  va_end(apc);

  return dst;
}

char *
vi_str_cat(char *dst, ...)
{
  va_list  ap;
  char    *ret;

  va_start(ap, dst);
  ret = vi_str_vcat(dst, ap);
  va_end(ap);

  return ret;
}

ssize_t
vi_fmt_vlen(char const *fmt, va_list ap)
{
  return vsnprintf(NULL, 0, fmt, ap);
}

ssize_t
vi_fmt_vsize(char const *fmt, va_list ap)
{
  return vi_fmt_vlen(fmt, ap) + /* null */ 1;
}

ssize_t
vi_fmt_len(char const *fmt, ...)
{
  va_list ap;
  ssize_t ret;

  va_start(ap, fmt);
  ret = vi_fmt_vlen(fmt, ap);
  va_end(ap);

  return ret;
}

ssize_t
vi_fmt_size(char const *fmt, ...)
{
  va_list ap;
  ssize_t ret;

  va_start(ap, fmt);
  ret = vi_fmt_vsize(fmt, ap);
  va_end(ap);

  return ret;
}

char *
vi_str_vfmt(char const *fmt, va_list ap)
{
  va_list  apc;
  char    *ret;
  size_t   ret_size;

  va_copy(apc, ap);
  ret_size = vi_fmt_vsize(fmt, apc);
  va_end(apc);

  ret = malloc(ret_size);
  snprintf(ret, ret_size, fmt, ap);

  return ret;
}

char *
vi_str_fmt(char const *fmt, ...)
{
  va_list  ap;
  char    *ret;

  va_start(ap, fmt);
  ret = vi_str_vfmt(fmt, ap);
  va_end(ap);

  return ret;
}

char const *
vi_str_str(char const *trg, char const *key)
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

#endif /* defined(VI_LIB_IMPLEMENTATION) || defined(VI_STRING_IMPLEMENTATION) */

#endif//__VI_STRING_H
