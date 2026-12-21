// Copyright (c) 2026 vacuum-infinitum
// SPDX-License-Identifier: MIT

#ifndef __VI_MEMORY__OPERATIONS_H
#define __VI_MEMORY__OPERATIONS_H

#include "../compiler.h"

#include <stdlib.h>
#include <string.h>

#define _mem_zero_n(__x, __n, x, n)                      \
({                                                       \
  __auto __x = (x);                                      \
  usize  __n = as_usize(n);                              \
  (__n > 0) ? memset(__x, 0, size_of(*__x) * __n) : __x; \
})

#define _mem_eq_n(__m1, __m2, __n, m1, m2, n)                    \
({                                                               \
  __auto __m1 = (m1);                                            \
  __auto __m2 = (m2);                                            \
  usize  __n  = as_usize(n);                                     \
  (__n == 0) || (0 == memcmp(__m1, __m2, size_of(*__m1) * __n)); \
})

/* no multiple evaluation of `m1` or `m2` because `object_size_at` is unevaluated */
#define _mem_eq(m1, m2)                                   \
({                                                        \
  static_assert(object_size_at(m1) == object_size_at(m2), \
                "object size mismatch in mem_eq(); "      \
                "use mem_eq_n() instead");                \
  (0 == memcmp((m1), (m2), object_size_at(m1)));          \
})

#define mem_zero(x)         memset((x), 0, object_size_at(x))
#define mem_zero_n(x, n)    _mem_zero_n(UNISYM, UNISYM, x, n)

#define mem_eq(m1, m2)      _mem_eq(m1, m2)
#define mem_eq_n(m1, m2, n) _mem_eq_n(UNISYM, UNISYM, UNISYM, m1, m2, n)

__nodiscard void *
mem_dup(void const *src, usize size);

void
mem_swap(void *m1, void *m2, usize size);

#include "../__implementation/config.h"
#if USE_VI_LIB_IMPLEMENTATION

void *
mem_dup(void const *src, usize size)
{
  void *dst;

  if (!src || !size)
    return nullptr;

  dst = malloc(size);
  if (!dst)
    return nullptr;

  dst = memcpy(dst, src, size);
  return dst;
}

void
mem_swap(void *m1, void *m2, usize size)
{
  u8 *p = m1;
  u8 *q = m2;
  u8  tmp[64];

  if (unlikely(p == q || size == 0))
    return;

  while (size >= size_of(tmp)) {
    memcpy(tmp, p, size_of(tmp));
    memcpy(p,   q, size_of(tmp));
    memcpy(q, tmp, size_of(tmp));
    p    += size_of(tmp);
    q    += size_of(tmp);
    size -= size_of(tmp);
  }

  if (size > 0) {
    memcpy(tmp, p, size);
    memcpy(p,   q, size);
    memcpy(q, tmp, size);
  }
}

#if USE_VI_LIB_IMPLEMENTATION_EMBEDDED_TESTS
#include "../__implementation/embedded_test.h"

declare_implementation_embedded_test(mem_zero)
{
  typedef struct {
    i32 a;
    u64 b;
  } item_t;

  /* 1. bounded array (`mem_zero_n` & `mem_zero`) */
  u32 buf[4] = { 1u, 2u, 3u, 4u };

  mem_zero_n(buf, 2);
  expect_eq(buf[0], 0u);
  expect_eq(buf[1], 0u);
  expect_eq(buf[2], 3u);
  expect_eq(buf[3], 4u);

  mem_zero_n(buf, 0); /* zero-count is a safe no-op */
  expect_eq(buf[2], 3u);
  expect_eq(buf[3], 4u);

  mem_zero(buf);
  for (usize i = 0; i < count_of(buf); ++i)
    expect_eq(buf[i], 0u);

  /* 2. pointer to primitive (`T *`) */
  u64 val = 0x1122334455667788ull;
  mem_zero(&val);
  expect_eq(val, 0ull);

  /* 3. pointer to composite (`struct T *`) */
  item_t item = { .a = -42, .b = 0xDEADBEEFull };
  mem_zero(&item);
  expect_eq(item.a, 0);
  expect_eq(item.b, 0ull);

  /* 4. pointer to bounded array (`T (*)[N]`) */
  u16 grid[2][3] = { { 1u, 2u, 3u }, { 4u, 5u, 6u } };
  mem_zero(&grid);
  for (usize r = 0; r < count_of(grid); ++r)
    for (usize c = 0; c < count_of(grid[r]); ++c)
      expect_eq(grid[r][c], 0u);
}

declare_implementation_embedded_test(mem_eq)
{
  typedef struct {
    i32 a;
    u64 b;
  } item_t;

  /* 1. bounded arrays (`mem_eq` & `mem_eq_n`) */
  u8 a[4] = { 0x10, 0x20, 0x30, 0x40 };
  u8 b[4] = { 0x10, 0x20, 0x30, 0x40 };
  u8 c[4] = { 0x10, 0x20, 0x30, 0xff };

  expect_true(mem_eq(a, b));
  expect_false(mem_eq(a, c));
  expect_true(mem_eq_n(a, c, 3));
  expect_false(mem_eq_n(a, c, 4));
  expect_true(mem_eq_n(a, c, 0));

  /* 2. pointers to primitives (`T *`) */
  u64 x = 0x0102030405060708ull;
  u64 y = 0x0102030405060708ull;
  u64 z = 0x0102030405060709ull;

  expect_true(mem_eq(&x, &y));
  expect_false(mem_eq(&x, &z));

  /* 3. pointers to composites (`struct T *`)
        (zero-initialized first so padding bytes are deterministic) */
  item_t s1, s2, s3;
  mem_zero(&s1);
  mem_zero(&s2);
  mem_zero(&s3);

  s1.a = 7; s1.b = 42ull;
  s2.a = 7; s2.b = 42ull;
  s3.a = 7; s3.b = 99ull;

  expect_true(mem_eq(&s1, &s2));
  expect_false(mem_eq(&s1, &s3));

  /* 4. mixed bounded array (`T[N]`) and pointer-to-array (`T (*)[N]`) */
  expect_true(mem_eq(a, &b));
  expect_false(mem_eq(&a, c));
}

declare_implementation_embedded_test(mem_dup)
{
  u8 src[4] = { 0xde, 0xad, 0xbe, 0xef };

  /* null pointer or zero size returns `nullptr` */
  expect_eq(mem_dup(nullptr, size_of(src)), nullptr);
  expect_eq(mem_dup(src,     0),             nullptr);

  /* valid buffer duplication */
  u8 *dup = mem_dup(src, size_of(src));
  assert_ne(dup, nullptr);
  expect_ne(dup, src);
  expect_mem_eq_n(dup, src, count_of(src));
  mem_free(dup);
}

declare_implementation_embedded_test(mem_swap)
{
  u8 lhs[160];
  u8 rhs[160];
  u8 exp_lhs[160];
  u8 exp_rhs[160];

  for (usize i = 0; i < count_of(lhs); ++i) {
    lhs[i]     = as_u8(i);
    rhs[i]     = as_u8(0xffu - i);
    exp_lhs[i] = rhs[i];
    exp_rhs[i] = lhs[i];
  }

  /* self-swap and zero-size are safe no-ops */
  mem_swap(lhs, lhs, size_of(lhs));
  mem_swap(lhs, rhs, 0);
  expect_mem_eq(lhs, exp_rhs);

  /* full 160-byte swap exercises both 64-byte chunked loop and 32-byte tail */
  mem_swap(lhs, rhs, size_of(lhs));
  expect_mem_eq(lhs, exp_lhs);
  expect_mem_eq(rhs, exp_rhs);
}

#endif // USE_VI_LIB_IMPLEMENTATION_EMBEDDED_TESTS
#endif // USE_VI_LIB_IMPLEMENTATION
#endif // __VI_MEMORY__OPERATIONS_H
