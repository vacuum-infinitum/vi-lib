// Copyright (c) 2026 vacuum-infinitum
// SPDX-License-Identifier: MIT

#ifndef __VI_PRINT_H
#define __VI_PRINT_H

#include "compiler.h"

#include <errno.h>
#include <stdio.h>

int
pr_out(char const * restrict format, ...)
  __format_printf(1, 2);

int
pr_err(char const * restrict format, ...)
  __format_printf(1, 2);

int
pr_outln(char const * restrict format, ...)
  __format_printf(1, 2);

int
pr_errln(char const * restrict format, ...)
  __format_printf(1, 2);


#include "__implementation_config.h"
#if USE_VI_LIB_IMPLEMENTATION
#include "utility/string_builder.h"

int
pr_out(char const * restrict format, ...)
{
  struct string_builder sb;
  va_list               ap;
  int                   rc;

  rc = sb_ctor(&sb);
  if (rc < 0)
    return rc;

  va_start(ap, format);
  rc = sb_vappend(&sb, format, ap);
  va_end(ap);
  if (rc < 0)
    goto __sb_dtor;

  rc = fwrite_sb(stdout, &sb);

__sb_dtor:
  sb_dtor(&sb);
  return rc;
}

int
pr_err(char const * restrict format, ...)
{
  struct string_builder sb;
  va_list               ap;
  int                   rc;

  rc = sb_ctor(&sb);
  if (rc < 0)
    return rc;

  va_start(ap, format);
  rc = sb_vappend(&sb, format, ap);
  va_end(ap);
  if (rc < 0)
    goto __sb_dtor;

  rc = fwrite_sb(stderr, &sb);

__sb_dtor:
  sb_dtor(&sb);
  return rc;
}

int
pr_outln(char const * restrict format, ...)
{
  struct string_builder sb;
  va_list               ap;
  int                   rc;

  rc = sb_ctor(&sb);
  if (rc < 0)
    return rc;

  va_start(ap, format);
  rc = sb_vappend(&sb, format, ap);
  va_end(ap);
  if (rc < 0)
    goto __sb_dtor;

  rc = sb_append_char(&sb, '\n');
  if (rc < 0)
    goto __sb_dtor;

  rc = fwrite_sb(stdout, &sb);

__sb_dtor:
  sb_dtor(&sb);
  return rc;
}

int
pr_errln(char const * restrict format, ...)
{
  struct string_builder sb;
  va_list               ap;
  int                   rc;

  rc = sb_ctor(&sb);
  if (rc < 0)
    return rc;

  va_start(ap, format);
  rc = sb_vappend(&sb, format, ap);
  va_end(ap);
  if (rc < 0)
    goto __sb_dtor;

  rc = sb_append_char(&sb, '\n');
  if (rc < 0)
    goto __sb_dtor;

  rc = fwrite_sb(stderr, &sb);

__sb_dtor:
  sb_dtor(&sb);
  return rc;
}

#endif // USE_VI_LIB_IMPLEMENTATION
#endif // __VI_PRINT_H
