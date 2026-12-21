// Copyright (c) 2026 vacuum-infinitum
// SPDX-License-Identifier: MIT

#ifndef __VI_UTILITY__XCONVERTER_H
#define __VI_UTILITY__XCONVERTER_H

#include "../compiler.h"

/* Converts a 4-bit value [0..15] to its lowercase ASCII hex digit ('0'-'9', 'a'-'f'). */
__nodiscard char
to_xdigit1(u8 val);

/* Encodes an 8-bit unsigned byte as a 2-character lowercase ASCII hex pair in `dst`
    (not null-terminated). */
void
to_xdigit2(u8 val, char dst[static const 2]);

/* Converts a single ASCII hex digit ('0'-'9', 'a'-'f', 'A'-'F') to its
    4-bit numeric value [0..15]. Behavior is undefined for non-hex characters. */
__nodiscard u8
from_xdigit1(char const ch);

/* Converts a 2-character ASCII hex pair into an 8-bit unsigned byte.
    Behavior is undefined if either character is not a valid hex digit. */
__nodiscard u8
from_xdigit2(char const chs[static const 2]);

/* Encodes `src_size` bytes from `src` into `src_size * 2` lowercase ASCII hex
    characters in `dst` (not null-terminated). */
void
to_xstring(
  usize       src_size,
  u8    const src[static const restrict src_size],
  char        dst[static       restrict src_size * 2]);

/* Decodes `dst_size * 2` ASCII hex characters (case-insensitive) from `src` into
    `dst_size` bytes in `dst`. Returns `false` if any character is not a valid hex digit. */
__nodiscard bool
from_xstring(
  usize       dst_size,
  u8          dst[static       restrict dst_size],
  char  const src[static const restrict dst_size * 2]);

#include "../__implementation/config.h"
#if USE_VI_LIB_IMPLEMENTATION
#include <ctype.h>

static char const __xcharset[0x10] __nonstring = "0123456789abcdef";

char
to_xdigit1(u8 val)
{
  assert(val < 0x10);
  return __xcharset[val & 0x0f];
}

void
to_xdigit2(u8 byte, char dst[static const 2])
{
  dst[0] = to_xdigit1((byte >> 4) & 0x0f);
  dst[1] = to_xdigit1((byte >> 0) & 0x0f);
}

u8
from_xdigit1(char const ch)
{
  if (isdigit(as_u8(ch)))     return as_u8(ch - '0');
  if (ch >= 'A' && ch <= 'F') return as_u8(ch - 'A' + 10);
  if (ch >= 'a' && ch <= 'f') return as_u8(ch - 'a' + 10);
  assert(false && "invalid hex digit in from_xdigit1()");
  unreachable();
}

u8
from_xdigit2(char const chs[static const 2])
{
  return as_u8((from_xdigit1(chs[0]) << 4)
             | (from_xdigit1(chs[1]) << 0));
}

void
to_xstring(
  usize       src_size,
  u8    const src[static const restrict src_size],
  char        dst[static       restrict src_size * 2])
{
  assert(src_size > 0);
  assert(src != nullptr);
  assert(dst != nullptr);

  u8   const *s_it   = src;
  u8   const *s_it_e = src + src_size;
  char       *d_it   = dst;

  while (s_it < s_it_e) {
    to_xdigit2(*s_it++, d_it);
    d_it += 2;
  }
}

bool
from_xstring(
  usize       dst_size,
  u8          dst[static       restrict dst_size],
  char  const src[static const restrict dst_size * 2])
{
  assert(dst_size > 0);
  assert(dst != nullptr);
  assert(src != nullptr);

  u8         *d_it   = dst;
  char const *s_it   = src;
  char const *s_it_e = src + (dst_size * 2);
  char const *byte_b;

  while (s_it < s_it_e) {
    byte_b = s_it;
    if (!isxdigit(as_u8(*s_it++))
     || s_it == s_it_e
     || !isxdigit(as_u8(*s_it++)))
      return false;

    *d_it++ = from_xdigit2(byte_b);
  }

  return true;
}

#if USE_VI_LIB_IMPLEMENTATION_EMBEDDED_TESTS
#include "../__implementation/embedded_test.h"

declare_implementation_embedded_test(to_xdigit)
{
  expect_eq(to_xdigit1(0x0), '0');
  expect_eq(to_xdigit1(0x9), '9');
  expect_eq(to_xdigit1(0xa), 'a');
  expect_eq(to_xdigit1(0xf), 'f');

  char        buf[2] = {0};
  usize const sz     = size_of(buf);
  to_xdigit2(0x00, buf);
  expect_mem_eq_n(buf, "00", sz);

  to_xdigit2(0x0f, buf);
  expect_mem_eq_n(buf, "0f", sz);

  to_xdigit2(0xf0, buf);
  expect_mem_eq_n(buf, "f0", sz);

  to_xdigit2(0xab, buf);
  expect_mem_eq_n(buf, "ab", sz);

  to_xdigit2(0xff, buf);
  expect_mem_eq_n(buf, "ff", sz);
}

declare_implementation_embedded_test(from_xdigit)
{
  expect_eq(from_xdigit1('0'), 0x0u);
  expect_eq(from_xdigit1('9'), 0x9u);
  expect_eq(from_xdigit1('a'), 0xau);
  expect_eq(from_xdigit1('f'), 0xfu);
  expect_eq(from_xdigit1('A'), 0xAu);
  expect_eq(from_xdigit1('F'), 0xFu);

  expect_eq(from_xdigit2("00"), 0x00u);
  expect_eq(from_xdigit2("0f"), 0x0fu);
  expect_eq(from_xdigit2("f0"), 0xf0u);
  expect_eq(from_xdigit2("aB"), 0xabu);
  expect_eq(from_xdigit2("FF"), 0xffu);
}

declare_implementation_embedded_test(to_xstring)
{
  u8   const src[]                     = { 0x00, 0x01, 0x7f, 0x80, 0xde, 0xad, 0xbe, 0xef, 0xff };
  char       dst[size_of(src) * 2 + 1] = {0};

  to_xstring(size_of(src), src, dst);
  expect_mem_eq(dst, "00017f80deadbeefff");

  /* 1-byte minimum valid input */
  u8   const byte    = 0x5a;
  char       pair[2] = {0};
  to_xstring(1, &byte, pair);
  expect_mem_eq_n(pair, "5a", size_of(pair));
}

declare_implementation_embedded_test(from_xstring)
{
  u8 const expected[]             = { 0x00, 0x01, 0x7f, 0x80, 0xde, 0xad, 0xbe, 0xef, 0xff };
  u8       dst[size_of(expected)] = {0};

  /* lowercase, uppercase, and mixed-case inputs */
  expect_true(from_xstring(size_of(dst), dst, "00017f80deadbeefff"));
  expect_mem_eq(dst, expected);

  mem_zero(dst);
  expect_true(from_xstring(size_of(dst), dst, "00017F80DEADBEEFFF"));
  expect_mem_eq(dst, expected);

  mem_zero(dst);
  expect_true(from_xstring(size_of(dst), dst, "00017f80DeAdBeEfFf"));
  expect_mem_eq(dst, expected);

  /* invalid hex characters */
  u8 bad[4] = {0};
  expect_false(from_xstring(size_of(bad), bad, "0011223g"));
  expect_false(from_xstring(size_of(bad), bad, "001122g3"));
  expect_false(from_xstring(size_of(bad), bad, "00 12233"));
  expect_false(from_xstring(size_of(bad), bad, "001122\0\0"));

  /* 1-byte minimum valid input */
  u8 byte = 0;
  expect_true(from_xstring(1, &byte, "a5"));
  expect_eq(byte, 0xa5u);
}

declare_implementation_embedded_test(xstring_roundtrip)
{
  u8   src[256];
  u8   out[256]     = {0};
  char hex[256 * 2] = {0};

  for (usize i = 0; i < count_of(src); ++i)
    src[i] = as_u8(i);

  to_xstring(size_of(src), src, hex);
  expect_true(from_xstring(size_of(out), out, hex));
  expect_mem_eq(src, out);
}

#endif // USE_VI_LIB_IMPLEMENTATION_EMBEDDED_TESTS
#endif // USE_VI_LIB_IMPLEMENTATION
#endif // __VI_UTILITY__XCONVERTER_H
