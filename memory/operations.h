// Copyright (c) 2026 vacuum-infinitum
// SPDX-License-Identifier: MIT

#ifndef __VI_MEMORY__OPERATIONS_H
#define __VI_MEMORY__OPERATIONS_H

#include "../compiler.h"

#include <string.h>

static always_inline void *
mem_copy(void * restrict dst, void const * restrict src, usize size)
{
  assert(dst != nullptr || size == 0);
  assert(src != nullptr || size == 0);
  return likely(size > 0) ? (memcpy)(dst, src, size) : dst;
}

static always_inline void *
mem_move(void *dst, void const *src, usize size)
{
  assert(dst != nullptr || size == 0);
  assert(src != nullptr || size == 0);
  return likely(size > 0) ? (memmove)(dst, src, size) : dst;
}

static always_inline void *
mem_set(void *dst, i32 val, usize size)
{
  assert(dst != nullptr || size == 0);
  return likely(size > 0) ? (memset)(dst, val, size) : dst;
}

#define _mem_zero_n(__x, __n, x, n)     \
({                                      \
  auto_type __x = (x);                  \
  usize     __n = as_usize(n);          \
  mem_set(__x, 0, size_of(*__x) * __n); \
})

#define mem_zero(x) \
  mem_set((x), 0, object_size_at(x))

#define mem_zero_n(x, n) \
  _mem_zero_n(UNISYM, UNISYM, x, n)

__nodiscard static always_inline i32
mem_compare(void const *m1, void const *m2, usize size)
{
  assert(m1 != nullptr || size == 0);
  assert(m2 != nullptr || size == 0);
  return likely(size > 0) ? (memcmp)(m1, m2, size) : 0;
}

#define _mem_equal(m1, m2)                                \
({                                                        \
  static_assert(object_size_at(m1) == object_size_at(m2), \
                "object size mismatch in mem_equal(); "   \
                "use mem_equal_n() instead");             \
  (0 == mem_compare((m1), (m2), object_size_at(m1)));     \
})

#define _mem_equal_n(__m1, __m2, __n, m1, m2, n)        \
({                                                      \
  auto_type __m1 = (m1);                                \
  auto_type __m2 = (m2);                                \
  usize     __n  = as_usize(n);                         \
  (0 == mem_compare(__m1, __m2, size_of(*__m1) * __n)); \
})

#define mem_equal(m1, m2) \
  _mem_equal(m1, m2)

#define mem_equal_n(m1, m2, n) \
  _mem_equal_n(UNISYM, UNISYM, UNISYM, m1, m2, n)

__nodiscard static always_inline void const *
__mem_find(void const *ptr, i32 val, usize size)
{
  assert(ptr != nullptr || size == 0);
  return likely(size > 0) ? (memchr)(ptr, val, size) : nullptr;
}

__nodiscard void const *
__mem_rfind(void const *ptr, i32 val, usize size);

#define mem_find(ptr, val, size) \
  invoke_preserve_pointer_cv(__mem_find, ptr, val, size)

#define mem_rfind(ptr, val, size) \
  invoke_preserve_pointer_cv(__mem_rfind, ptr, val, size)

__nodiscard void *
mem_dup(void const *src, usize size);

void
mem_swap(void *m1, void *m2, usize size);

#include "../__implementation/config.h"
#if USE_VI_LIB_IMPLEMENTATION
#include "allocator.h"

void const *
__mem_rfind(void const *ptr, i32 val, usize size)
{
  u8 const *p = ptr;
  u8 const  v = as_u8(val);

  assert(ptr != nullptr || size == 0);

  while (size > 0) {
    --size;
    if (p[size] == v)
      return as(void *, p + size);
  }

  return nullptr;
}

void *
mem_dup(void const *src, usize size)
{
  void *dst;

  if (!src || !size)
    return nullptr;

  dst = mem_alloc(size);
  if (!dst)
    return nullptr;

  return mem_copy(dst, src, size);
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
    mem_copy(tmp, p, size_of(tmp));
    mem_copy(p,   q, size_of(tmp));
    mem_copy(q, tmp, size_of(tmp));
    p    += size_of(tmp);
    q    += size_of(tmp);
    size -= size_of(tmp);
  }

  if (size > 0) {
    mem_copy(tmp, p, size);
    mem_copy(p,   q, size);
    mem_copy(q, tmp, size);
  }
}

#if USE_VI_LIB_IMPLEMENTATION_EMBEDDED_TESTS
#include "../__implementation/embedded_test.h"

declare_implementation_embedded_test(mem_copy_move_set)
{
  u8 src[8] = { 1, 2, 3, 4, 5, 6, 7, 8 };
  u8 dst[8] = { 0 };

  /* zero-length calls with `nullptr` are safe no-ops (no UBSan nonnull error) */
  expect_eq(mem_copy(nullptr, nullptr, 0), nullptr);
  expect_eq(mem_move(nullptr, nullptr, 0), nullptr);
  expect_eq(mem_set(nullptr, 0xff, 0),     nullptr);

  /* `mem_copy` */
  expect_eq(mem_copy(dst, src, size_of(src)), dst);
  expect_mem_eq(dst, src);

  /* overlapping `mem_move` (shift right by 2 bytes) */
  expect_eq(mem_move(dst + 2, dst, 6), dst + 2);
  u8 const expected_move[8] = { 1, 2, 1, 2, 3, 4, 5, 6 };
  expect_mem_eq(dst, expected_move);

  /* `mem_set` */
  expect_eq(mem_set(dst, 0x5a, size_of(dst)), dst);
  for (usize i = 0; i < count_of(dst); ++i)
    expect_eq(dst[i], 0x5au);
}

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

  mem_zero_n(buf, 0);
  expect_eq(buf[2], 3u);
  expect_eq(buf[3], 4u);

  mem_zero(buf);
  for (usize i = 0; i < count_of(buf); ++i)
    expect_eq(buf[i], 0u);

  /* 2. pointer to primitive */
  u64 val = 0x1122334455667788ull;
  mem_zero(&val);
  expect_eq(val, 0ull);

  /* 3. pointer to struct */
  item_t item = { .a = -42, .b = 0xdeadbeefull };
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

declare_implementation_embedded_test(mem_equal)
{
  typedef struct {
    i32 a;
    u64 b;
  } item_t;

  /* 1. bounded arrays (`mem_equal` & `mem_equal_n`) */
  u8 a[4] = { 0x10, 0x20, 0x30, 0x40 };
  u8 b[4] = { 0x10, 0x20, 0x30, 0x40 };
  u8 c[4] = { 0x10, 0x20, 0x30, 0xff };

  expect_true(mem_equal(a, b));
  expect_false(mem_equal(a, c));
  expect_true(mem_equal_n(a, c, 3));
  expect_false(mem_equal_n(a, c, 4));
  expect_true(mem_equal_n(a, c, 0));

  /* 2. pointers to primitives */
  u64 x = 0x0102030405060708ull;
  u64 y = 0x0102030405060708ull;
  u64 z = 0x0102030405060709ull;

  expect_true(mem_equal(&x, &y));
  expect_false(mem_equal(&x, &z));

  /* 3. pointers to structs (zeroed first so padding bytes are deterministic) */
  item_t s1, s2, s3;
  mem_zero(&s1);
  mem_zero(&s2);
  mem_zero(&s3);

  s1.a = 7; s1.b = 42ull;
  s2.a = 7; s2.b = 42ull;
  s3.a = 7; s3.b = 99ull;

  expect_true(mem_equal(&s1, &s2));
  expect_false(mem_equal(&s1, &s3));

  /* 4. mixed bounded array (`T[N]`) and pointer-to-array (`T (*)[N]`) */
  expect_true(mem_equal(a, &b));
  expect_false(mem_equal(&a, c));
}

declare_implementation_embedded_test(mem_find)
{
  u8       m_buf[4] = { 0x10, 0x20, 0x30, 0x40 };
  u8 const c_buf[4] = { 0x10, 0x20, 0x30, 0x40 };

  __unused auto_type vx = mem_find(nullptr, 0x20, 0);
  __unused auto_type mx = mem_find(m_buf,   0x20, 0);
  __unused auto_type cx = mem_find(c_buf,   0x20, 0);

  /* zero-length call with `nullptr` is a safe no-op */
  expect_eq(mem_find(nullptr, 0x20, 0), nullptr);
  expect_eq(mem_find(m_buf,   0x20, 0), nullptr);

  /* buffer of `mutables` finds last occurrence and returns `void *` */
  auto_type m_hit = mem_find(m_buf, 0x30, size_of(m_buf));
  static_assert(compatible_types(type_of(m_hit), void *), "");
  expect_eq(m_hit, &m_buf[2]);
  expect_eq(mem_find(m_buf, 0xff, size_of(m_buf)), nullptr);

  /* buffer of `constants` preserves constness and returns `void const *` */
  auto_type c_hit = mem_find(c_buf, 0x20, size_of(c_buf));
  static_assert(compatible_types(type_of(c_hit), void const *), "");
  expect_eq(c_hit, &c_buf[1]);
  expect_eq(mem_find(c_buf, 0xff, size_of(c_buf)), nullptr);
}

declare_implementation_embedded_test(mem_rfind)
{
  u8       m_buf[5] = { 0x10, 0x20, 0x30, 0x20, 0x40 };
  u8 const c_buf[5] = { 0x10, 0x20, 0x30, 0x20, 0x40 };

  /* zero-length call with `nullptr` is a safe no-op */
  expect_eq(mem_rfind(nullptr, 0x20, 0), nullptr);
  expect_eq(mem_rfind(m_buf, 0x20, 0), nullptr);

  /* buffer of `mutables` finds last occurrence and returns `void *` */
  auto_type m_hit = mem_rfind(m_buf, 0x20, size_of(m_buf));
  static_assert(compatible_types(type_of(m_hit), void *), "");
  expect_eq(m_hit, &m_buf[3]);
  expect_eq(mem_rfind(m_buf, 0xff, size_of(m_buf)), nullptr);

  /* buffer of `constants` preserves constness and returns `void const *` */
  auto_type c_hit = mem_rfind(c_buf, 0x20, size_of(c_buf));
  static_assert(compatible_types(type_of(c_hit), void const *), "");
  expect_eq(c_hit, &c_buf[3]);
  expect_eq(mem_rfind(c_buf, 0xff, size_of(c_buf)), nullptr);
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
