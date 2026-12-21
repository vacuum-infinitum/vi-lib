// Copyright (c) 2026 vacuum-infinitum
// SPDX-License-Identifier: MIT

#ifndef __VI_UTILITY__STRING_BUILDER_H
#define __VI_UTILITY__STRING_BUILDER_H

#include "../compiler.h"
#include "../memory.h"
#include "../containers/string_view.h"

#include <stdarg.h>
#include <stdio.h>

struct string_builder {
  FILE  *stream;
  char  *data;
  usize  size;
};

__nodiscard i32
sb_ctor(struct string_builder *sb);

__nodiscard i32
sb_ctor_locking(struct string_builder *sb);

void
sb_dtor(struct string_builder *sb);

__nodiscard i32
sb_append_char(struct string_builder *sb, char c);

__nodiscard i32
__sb_append_data(struct string_builder * restrict sb,
                 void const * restrict data, usize size, usize count);

#define sb_append_data(sb, data, count) \
  __sb_append_data((sb), (data), element_size_of(data), count)

__nodiscard i32
sb_vappend(struct string_builder * restrict sb,
           char const * restrict format, va_list ap)
  __format_printf(2, 0);

__nodiscard i32
sb_append(struct string_builder * restrict sb,
          char const * restrict format, ...)
  __format_printf(2, 3);

void
sb_clear(struct string_builder *sb);

struct string_view
sb_view(struct string_builder *sb);

__nodiscard char *
sb_finalize_n(struct string_builder *sb, usize *size);

__nodiscard char *
sb_finalize(struct string_builder *sb);

i32
fwrite_sb(FILE *stream, struct string_builder *sb);

#include "../__implementation/config.h"
#if USE_VI_LIB_IMPLEMENTATION
#include <errno.h>
#include <stdio_ext.h>

static inline i32
__sb_ctor(struct string_builder *sb)
{
  sb->data   = nullptr;
  sb->size   = 0;
  sb->stream = open_memstream(&sb->data, &sb->size);
  if (!sb->stream)
    return -errno;

  return 0;
}

i32
sb_ctor(struct string_builder *sb)
{
  i32 rc = __sb_ctor(sb);
  if (rc < 0)
    return rc;

  __fsetlocking(sb->stream, FSETLOCKING_BYCALLER);
  return 0;
}

void
sb_dtor(struct string_builder *sb)
{
  if (sb->stream)
    fclose(sb->stream);

  mem_free(sb->data);
  mem_zero(sb);
}

i32
sb_ctor_locking(struct string_builder *sb)
{
  i32 rc = __sb_ctor(sb);
  if (rc < 0)
    return rc;

  __fsetlocking(sb->stream, FSETLOCKING_INTERNAL);
  return 0;
}

static always_inline i32
__sb_append_result(struct string_builder *sb)
{
  assert(sb->stream);
  return ferror(sb->stream) ? -1 : 0;
}

i32
sb_append_char(struct string_builder *sb, char c)
{
  assert(sb->stream);
  fputc(c, sb->stream);
  return __sb_append_result(sb);
}

i32
__sb_append_data(struct string_builder * restrict sb,
                 void const * restrict data, usize size, usize count)
{
  assert(sb->stream);
  fwrite(data, size, count, sb->stream);
  return __sb_append_result(sb);
}

i32
sb_vappend(struct string_builder * restrict sb,
           char const * restrict format, va_list ap)
{
  va_list apc;
  assert(sb->stream);

  va_copy(apc, ap);
  vfprintf(sb->stream, format, apc);
  va_end(apc);
  return __sb_append_result(sb);
}

i32
sb_append(struct string_builder * restrict sb,
          char const * restrict format, ...)
{
  va_list ap;
  i32     rc;
  assert(sb->stream);

  va_start(ap, format);
  rc = sb_vappend(sb, format, ap);
  va_end(ap);
  return rc;
}

void
sb_clear(struct string_builder *sb)
{
  assert(sb->stream);

  if (sb->data)
    mem_set(sb->data, '\0', sb->size);

  rewind(sb->stream);
  fflush(sb->stream);
}

struct string_view
sb_view(struct string_builder *sb)
{
  assert(sb->stream);
  fflush(sb->stream);
  return make_sv_explicit(sb->data, sb->size);
}

char *
sb_finalize_n(struct string_builder *sb, usize *size)
{
  char *data;
  assert(sb->stream);
  fclose(sb->stream);

  data = sb->data;
  if (size)
    *size = sb->size;

  mem_zero(sb);
  return data;
}

char *
sb_finalize(struct string_builder *sb)
{
  return sb_finalize_n(sb, nullptr);
}

i32
fwrite_sb(FILE *stream, struct string_builder *sb)
{
  struct string_view sv = sb_view(sb);
  usize              written;

  if (sv_empty(&sv))
    return 0;

  written = fwrite(sv_data(&sv), 1, sv_size(&sv), stream);
  if (written != sv_size(&sv))
    return -EIO;

  return 0;
}

#if USE_VI_LIB_IMPLEMENTATION_EMBEDDED_TESTS
#include "../__implementation/embedded_test.h"

declare_implementation_embedded_test(string_builder)
{
  struct string_builder  sb;
  struct string_view     sv;
  char                  *s;
  usize                  n;
  i32                    r;

  assert_eq(sb_ctor(&sb), 0);

  expect_ne(sb.stream, nullptr);
  expect_eq(sb.data,   nullptr);
  expect_eq(sb.size,   0u);

  r = sb_append_char(&sb, 'H');
  expect_eq(r,       0);
  expect_eq(sb.data, nullptr);
  expect_eq(sb.size, 0u);

  sv = sb_view(&sb);
  assert_ne(sb.data, nullptr);
  expect_eq(sb.size,      1u);
  expect_eq(sb.data[0],   'H');
  assert_ne(sv_data(&sv), nullptr);
  expect_eq(sv_size(&sv), 1u);
  expect_eq(sv_first(&sv), 'H');

  r = sb_append(&sb, "ello World");
  expect_eq(r,       0);
  assert_ne(sb.data, nullptr);
  expect_eq(sb.size, sv_size(&sv));

  sv = sb_view(&sb);
  expect_true(sv_is_equal(&sv, "Hello World"));

  r = sb_append_data(&sb, char2s('!'), 1);
  expect_eq(r,       0);
  assert_ne(sb.data, nullptr);
  expect_eq(sb.size, sv_size(&sv));

  s = sb_finalize_n(&sb, &n);
  assert_ne(s,         nullptr);
  expect_ne(n,         0u);
  expect_eq(sb.stream, nullptr);
  expect_eq(sb.data,   nullptr);
  expect_eq(sb.size,   0u);

  sv = make_sv(s);
  expect_eq(sv_size(&sv), n);
  expect_true(sv_is_equal(&sv, "Hello World!"));

  mem_free(s);
  sb_dtor(&sb);
}

#endif // USE_VI_LIB_IMPLEMENTATION_EMBEDDED_TESTS
#endif // USE_VI_LIB_IMPLEMENTATION
#endif // __VI_UTILITY__STRING_BUILDER_H
