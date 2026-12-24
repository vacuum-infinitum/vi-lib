// Copyright (c) 2026 vacuum-infinitum
// SPDX-License-Identifier: MIT

#ifndef __VI_PRINT_H
#define __VI_PRINT_H

#include "compiler.h"

#include <stdarg.h>
#include <stdio.h>

i32
pr_vstream(FILE * restrict stream, char const * restrict format, va_list ap)
  __format_printf(2, 0);

i32
pr_vstreamln(FILE * restrict stream, char const * restrict format, va_list ap)
  __format_printf(2, 0);

i32
pr_stream(FILE * restrict stream, char const * restrict format, ...)
  __format_printf(2, 3);

i32
pr_streamln(FILE * restrict stream, char const * restrict format, ...)
  __format_printf(2, 3);

i32
pr_out(char const * restrict format, ...)
  __format_printf(1, 2);

i32
pr_err(char const * restrict format, ...)
  __format_printf(1, 2);

i32
pr_outln(char const * restrict format, ...)
  __format_printf(1, 2);

i32
pr_errln(char const * restrict format, ...)
  __format_printf(1, 2);

#include "__implementation/config.h"
#if USE_VI_LIB_IMPLEMENTATION
#include <errno.h>

i32
pr_vstream(FILE * restrict stream, char const * restrict format, va_list ap)
{
  assert(stream != nullptr);
  assert(format != nullptr);

  i32 const rc = vfprintf(stream, format, ap);
  if (unlikely(rc < 0))
    return -EIO;

  return rc;
}

i32
pr_vstreamln(FILE * restrict stream, char const * restrict format, va_list ap)
{
  assert(stream != nullptr);
  assert(format != nullptr);

  flockfile(stream);
  i32 const rc  = vfprintf(stream, format, ap);
  i32 const nl  = (rc >= 0) ? putc_unlocked('\n', stream) : EOF;
  funlockfile(stream);

  if (unlikely(rc < 0 || nl == EOF))
    return -EIO;

  return rc + 1;
}

i32
pr_stream(FILE * restrict stream, char const * restrict format, ...)
{
  va_list ap;
  va_start(ap, format);
  i32 const rc = pr_vstream(stream, format, ap);
  va_end(ap);
  return rc;
}

i32
pr_streamln(FILE * restrict stream, char const * restrict format, ...)
{
  va_list ap;
  va_start(ap, format);
  i32 const rc = pr_vstreamln(stream, format, ap);
  va_end(ap);
  return rc;
}

i32
pr_out(char const * restrict format, ...)
{
  va_list ap;
  va_start(ap, format);
  i32 const rc = pr_vstream(stdout, format, ap);
  va_end(ap);
  return rc;
}

i32
pr_err(char const * restrict format, ...)
{
  va_list ap;
  va_start(ap, format);
  i32 const rc = pr_vstream(stderr, format, ap);
  va_end(ap);
  return rc;
}

i32
pr_outln(char const * restrict format, ...)
{
  va_list ap;
  va_start(ap, format);
  i32 const rc = pr_vstreamln(stdout, format, ap);
  va_end(ap);
  return rc;
}

i32
pr_errln(char const * restrict format, ...)
{
  va_list ap;
  va_start(ap, format);
  i32 const rc = pr_vstreamln(stderr, format, ap);
  va_end(ap);
  return rc;
}

#endif // USE_VI_LIB_IMPLEMENTATION
#endif // __VI_PRINT_H
