// Copyright (c) 2026 vacuum-infinitum
// SPDX-License-Identifier: MIT

#ifndef __VI_MEMORY__GROWTH_POLICY_H
#define __VI_MEMORY__GROWTH_POLICY_H

#include "../compiler.h"

typedef i32 (* growth_policy_fn)(usize sizeof1, usize  old_cnt, usize  old_cap,
                                 usize ext_cnt, usize *new_cnt, usize *new_cap);

/* exact growth (zero slack capacity) */
__nodiscard i32
compute_growth_exact(
  usize sizeof1, usize  old_cnt, usize  old_cap,
  usize ext_cnt, usize *new_cnt, usize *new_cap);

/* linear byte-quantum growth (64B cache line) */
__nodiscard i32
compute_growth_cacheline(
  usize sizeof1, usize  old_cnt, usize  old_cap,
  usize ext_cnt, usize *new_cnt, usize *new_cap);

/* linear byte-quantum growth (4096B page) */
__nodiscard i32
compute_growth_page(
  usize sizeof1, usize  old_cnt, usize  old_cap,
  usize ext_cnt, usize *new_cnt, usize *new_cap);

/* exponential growth (1.5x fractional) */
__nodiscard i32
compute_growth_1_5x(
  usize sizeof1, usize  old_cnt, usize  old_cap,
  usize ext_cnt, usize *new_cnt, usize *new_cap);

/* exponential growth (2x power-of-2) */
__nodiscard i32
compute_growth_pow2(
  usize sizeof1, usize  old_cnt, usize  old_cap,
  usize ext_cnt, usize *new_cnt, usize *new_cap);

#include "../__implementation/config.h"
#if USE_VI_LIB_IMPLEMENTATION
#include <errno.h>

/* linear growth helper: rounds required byte footprint up to a
    power-of-2 byte quantum (`step`), clamping to `max_cap` near `SIZE_MAX`. */
static i32
__compute_growth_linear_bytes(
  usize sizeof1, usize  old_cnt, usize  old_cap,
  usize ext_cnt, usize *new_cnt, usize *new_cap,
  usize step)
{
  usize const max_cap = SIZE_MAX / sizeof1;
  usize       tmp_cnt, req_bytes, aligned_bytes, tmp_cap;

  assert(sizeof1 > 0);
  assert(has_single_bit(step));
  assert(new_cnt != nullptr);
  assert(new_cap != nullptr);

  if (__builtin_add_overflow(old_cnt, ext_cnt, &tmp_cnt))
    return -EOVERFLOW;

  if (tmp_cnt > max_cap)
    return -EOVERFLOW;

  if (tmp_cnt <= old_cap) {
    *new_cnt = tmp_cnt;
    *new_cap = old_cap;
    return 0;
  }

  req_bytes = tmp_cnt * sizeof1;
  if (__builtin_add_overflow(req_bytes, step - 1, &aligned_bytes)) {
    tmp_cap = max_cap;
  } else {
    aligned_bytes &= ~(step - 1);
    tmp_cap        = aligned_bytes / sizeof1;
    if (tmp_cap > max_cap)
      tmp_cap = max_cap;
  }

  if (tmp_cap < tmp_cnt)
    tmp_cap = tmp_cnt;

  *new_cnt = tmp_cnt;
  *new_cap = tmp_cap;
  return 1;
}

/* fractional growth helper (`old_cap * mul / div`) */
static i32
__compute_growth_factor(
  usize sizeof1, usize  old_cnt, usize  old_cap,
  usize ext_cnt, usize *new_cnt, usize *new_cap,
  usize mul,     usize  div)
{
  usize const max_cap = SIZE_MAX / sizeof1;
  usize       tmp_cnt, tmp_cap;

  assert(sizeof1 > 0);
  assert(mul > div && div > 0);
  assert(new_cnt != nullptr);
  assert(new_cap != nullptr);

  if (__builtin_add_overflow(old_cnt, ext_cnt, &tmp_cnt))
    return -EOVERFLOW;

  if (tmp_cnt > max_cap)
    return -EOVERFLOW;

  if (tmp_cnt <= old_cap) {
    *new_cnt = tmp_cnt;
    *new_cap = old_cap;
    return 0;
  }

  if (__builtin_mul_overflow(old_cap, mul, &tmp_cap)) {
    usize const q = old_cap / div;
    usize const r = old_cap % div;
    usize       hi, lo;

    if (__builtin_mul_overflow(q, mul, &hi)) {
      tmp_cap = max_cap;
    } else {
      lo = __builtin_mul_overflow(r, mul, &lo) ? max_cap : (lo / div);
      if (__builtin_add_overflow(hi, lo, &tmp_cap) || tmp_cap > max_cap)
        tmp_cap = max_cap;
    }
  } else {
    tmp_cap /= div;
    if (tmp_cap > max_cap)
      tmp_cap = max_cap;
  }

  if (tmp_cap < tmp_cnt)
    tmp_cap = tmp_cnt;

  *new_cnt = tmp_cnt;
  *new_cap = tmp_cap;
  return 1;
}

i32
compute_growth_exact(
  usize sizeof1, usize  old_cnt, usize  old_cap,
  usize ext_cnt, usize *new_cnt, usize *new_cap)
{
  usize const max_cap = SIZE_MAX / sizeof1;
  usize       tmp_cnt;

  assert(sizeof1 > 0);
  assert(new_cnt != nullptr);
  assert(new_cap != nullptr);

  if (__builtin_add_overflow(old_cnt, ext_cnt, &tmp_cnt))
    /* new length overflows on calculation */
    return -EOVERFLOW;

  if (tmp_cnt > max_cap)
    /* new length overflows maximum capacity */
    return -EOVERFLOW;

  if (tmp_cnt <= old_cap) {
    *new_cnt = tmp_cnt;
    *new_cap = old_cap;
    /* new length fits current array capacity */
    return 0;
  }

  *new_cnt = tmp_cnt;
  *new_cap = tmp_cnt;
  return 1;
}

i32
compute_growth_cacheline(
  usize sizeof1, usize  old_cnt, usize  old_cap,
  usize ext_cnt, usize *new_cnt, usize *new_cap)
{
  return __compute_growth_linear_bytes(
    sizeof1, old_cnt, old_cap, ext_cnt, new_cnt, new_cap, 64);
}

i32
compute_growth_page(
  usize sizeof1, usize  old_cnt, usize  old_cap,
  usize ext_cnt, usize *new_cnt, usize *new_cap)
{
  return __compute_growth_linear_bytes(
    sizeof1, old_cnt, old_cap, ext_cnt, new_cnt, new_cap, 4096);
}


i32
compute_growth_1_5x(
  usize sizeof1, usize  old_cnt, usize  old_cap,
  usize ext_cnt, usize *new_cnt, usize *new_cap)
{
  return __compute_growth_factor(
    sizeof1, old_cnt, old_cap, ext_cnt, new_cnt, new_cap, 3, 2);
}

i32
compute_growth_pow2(
  usize sizeof1, usize  old_cnt, usize  old_cap,
  usize ext_cnt, usize *new_cnt, usize *new_cap)
{
  usize const max_pow2 = (SIZE_MAX >> 1) + 1;
  usize const max_cap  = SIZE_MAX / sizeof1;
  usize       tmp_cnt, tmp_cap;

  assert(sizeof1 > 0);
  assert(new_cnt != nullptr);
  assert(new_cap != nullptr);

  if (__builtin_add_overflow(old_cnt, ext_cnt, &tmp_cnt))
    /* new length overflows on calculation */
    return -EOVERFLOW;

  if (tmp_cnt > max_cap)
    /* new length overflows maximum capacity */
    return -EOVERFLOW;

  if (tmp_cnt <= old_cap) {
    *new_cnt = tmp_cnt;
    *new_cap = old_cap;
    /* new length fits current array capacity */
    return 0;
  }

  if (tmp_cnt > max_pow2) {
    /* next power of 2 overflows `usize`, clamp to `max_cap` */
    tmp_cap = max_cap;
  } else {
    /* calculate new capacity as next power of 2 */
    tmp_cap = bit_ceil(tmp_cnt);
    if (tmp_cap > max_cap)
      tmp_cap = max_cap;
  }

  *new_cnt = tmp_cnt;
  *new_cap = tmp_cap;
  return 1;
}


#if USE_VI_LIB_IMPLEMENTATION_EMBEDDED_TESTS
#include "../__implementation/embedded_test.h"

declare_implementation_embedded_test(compute_growth_exact)
{
  usize new_cnt, new_cap;
  i32   rc;

  rc = compute_growth_exact(size_of(u32), 4, 8, 4, &new_cnt, &new_cap);
  expect_eq(rc,      0);
  expect_eq(new_cnt, 8u);
  expect_eq(new_cap, 8u);

  rc = compute_growth_exact(size_of(u32), 0, 0, 0, &new_cnt, &new_cap);
  expect_eq(rc,      0);
  expect_eq(new_cnt, 0u);
  expect_eq(new_cap, 0u);

  rc = compute_growth_exact(size_of(u32), 4, 4, 3, &new_cnt, &new_cap);
  expect_eq(rc,      1);
  expect_eq(new_cnt, 7u);
  expect_eq(new_cap, 7u);

  rc = compute_growth_exact(size_of(u8), SIZE_MAX, SIZE_MAX, 1, &new_cnt, &new_cap);
  expect_eq(rc, -EOVERFLOW);

  usize const max_u32_cap = SIZE_MAX / size_of(u32);
  rc = compute_growth_exact(size_of(u32), max_u32_cap, max_u32_cap, 1, &new_cnt, &new_cap);
  expect_eq(rc, -EOVERFLOW);
}

declare_implementation_embedded_test(compute_growth_linear_bytes)
{
  usize new_cnt, new_cap;
  i32   rc;

  /* fits within existing capacity */
  rc = __compute_growth_linear_bytes(size_of(u32), 4, 16, 8, &new_cnt, &new_cap, 64);
  expect_eq(rc,       0);
  expect_eq(new_cnt, 12u);
  expect_eq(new_cap, 16u);

  /* rounds up to 64-byte quantum (16 u32s) and steps at boundary */
  rc = __compute_growth_linear_bytes(size_of(u32), 0, 0, 1, &new_cnt, &new_cap, 64);
  expect_eq(rc,       1);
  expect_eq(new_cnt,  1u);
  expect_eq(new_cap, 16u);

  rc = __compute_growth_linear_bytes(size_of(u32), 16, 16, 1, &new_cnt, &new_cap, 64);
  expect_eq(rc,       1);
  expect_eq(new_cnt, 17u);
  expect_eq(new_cap, 32u);

  /* non-power-of-2 element size (24B -> 2 per 64B line) */
  rc = __compute_growth_linear_bytes(24, 0, 0, 1, &new_cnt, &new_cap, 64);
  expect_eq(rc,      1);
  expect_eq(new_cnt, 1u);
  expect_eq(new_cap, 2u);

  /* clamps near max_cap without byte-alignment overflow */
  usize const max_u32_cap = SIZE_MAX / size_of(u32);
  rc = __compute_growth_linear_bytes(size_of(u32), max_u32_cap - 1, max_u32_cap - 1, 1, &new_cnt, &new_cap, 64);
  expect_eq(rc,      1);
  expect_eq(new_cnt, max_u32_cap);
  expect_eq(new_cap, max_u32_cap);

  /* overflow checks */
  rc = __compute_growth_linear_bytes(size_of(u8), SIZE_MAX, SIZE_MAX, 1, &new_cnt, &new_cap, 64);
  expect_eq(rc, -EOVERFLOW);

  rc = __compute_growth_linear_bytes(size_of(u32), max_u32_cap, max_u32_cap, 1, &new_cnt, &new_cap, 64);
  expect_eq(rc, -EOVERFLOW);

  /* public wrapper smoke checks */
  rc = compute_growth_cacheline(size_of(u8), 0, 0, 1, &new_cnt, &new_cap);
  expect_eq(rc,       1);
  expect_eq(new_cnt,  1u);
  expect_eq(new_cap, 64u);

  rc = compute_growth_page(size_of(u8), 0, 0, 1, &new_cnt, &new_cap);
  expect_eq(rc,         1);
  expect_eq(new_cnt,    1u);
  expect_eq(new_cap, 4096u);
}

declare_implementation_embedded_test(compute_growth_factor)
{
  usize new_cnt, new_cap;
  i32   rc;

  /* fits within existing capacity */
  rc = __compute_growth_factor(size_of(u32), 4, 8, 4, &new_cnt, &new_cap, 3, 2);
  expect_eq(rc,      0);
  expect_eq(new_cnt, 8u);
  expect_eq(new_cap, 8u);

  /* 1.5x scaling (8 * 3 / 2 == 12) */
  rc = __compute_growth_factor(size_of(u32), 8, 8, 1, &new_cnt, &new_cap, 3, 2);
  expect_eq(rc,       1);
  expect_eq(new_cnt,  9u);
  expect_eq(new_cap, 12u);

  /* falls back to tmp_cnt when 1.5x is smaller than requested extension */
  rc = __compute_growth_factor(size_of(u32), 2, 2, 10, &new_cnt, &new_cap, 3, 2);
  expect_eq(rc,       1);
  expect_eq(new_cnt, 12u);
  expect_eq(new_cap, 12u);

  /* intermediate multiplication overflow (`old_cap * 3 > SIZE_MAX`, `old_cap * 1.5 < SIZE_MAX`) */
  usize const large_cap = (SIZE_MAX / 2) + 10;
  usize const expected  = (large_cap / 2) * 3 + ((large_cap % 2) * 3) / 2;
  rc = __compute_growth_factor(size_of(u8), large_cap, large_cap, 1, &new_cnt, &new_cap, 3, 2);
  expect_eq(rc,      1);
  expect_eq(new_cnt, large_cap + 1);
  expect_eq(new_cap, expected);

  /* intermediate multiplication overflow that also exceeds `SIZE_MAX` (`old_cap * 1.5 > SIZE_MAX`) */
  usize const huge_cap = (SIZE_MAX / 4) * 3 + 10;
  rc = __compute_growth_factor(size_of(u8), huge_cap, huge_cap, 1, &new_cnt, &new_cap, 3, 2);
  expect_eq(rc,      1);
  expect_eq(new_cnt, huge_cap + 1);
  expect_eq(new_cap, SIZE_MAX);

  /* overflow checks */
  rc = __compute_growth_factor(size_of(u8), SIZE_MAX, SIZE_MAX, 1, &new_cnt, &new_cap, 3, 2);
  expect_eq(rc, -EOVERFLOW);

  /* public wrapper smoke check */
  rc = compute_growth_1_5x(size_of(u32), 8, 8, 1, &new_cnt, &new_cap);
  expect_eq(rc,       1);
  expect_eq(new_cnt,  9u);
  expect_eq(new_cap, 12u);
}

declare_implementation_embedded_test(compute_growth_pow2)
{
  usize new_cnt, new_cap;
  i32   rc;

  rc = compute_growth_pow2(size_of(u32), 4, 8, 4, &new_cnt, &new_cap);
  expect_eq(rc,      0);
  expect_eq(new_cnt, 8u);
  expect_eq(new_cap, 8u);

  rc = compute_growth_pow2(size_of(u32), 4, 4, 1, &new_cnt, &new_cap);
  expect_eq(rc,      1);
  expect_eq(new_cnt, 5u);
  expect_eq(new_cap, 8u);

  /* clamps near max_cap and SIZE_MAX without bit_ceil shift UB */
  usize const max_u32_cap   = SIZE_MAX / size_of(u32);
  usize const over_half_u32 = (max_u32_cap >> 1) + 2;
  rc = compute_growth_pow2(size_of(u32), over_half_u32 - 1, over_half_u32 - 1, 1, &new_cnt, &new_cap);
  expect_eq(rc,      1);
  expect_eq(new_cnt, over_half_u32);
  expect_eq(new_cap, max_u32_cap);

  usize const over_half_bytes = (SIZE_MAX >> 1) + 2;
  rc = compute_growth_pow2(size_of(u8), over_half_bytes - 1, over_half_bytes - 1, 1, &new_cnt, &new_cap);
  expect_eq(rc,      1);
  expect_eq(new_cnt, over_half_bytes);
  expect_eq(new_cap, SIZE_MAX);

  /* overflow checks */
  rc = compute_growth_pow2(size_of(u8), SIZE_MAX, SIZE_MAX, 1, &new_cnt, &new_cap);
  expect_eq(rc, -EOVERFLOW);

  rc = compute_growth_pow2(size_of(u32), max_u32_cap, max_u32_cap, 1, &new_cnt, &new_cap);
  expect_eq(rc, -EOVERFLOW);
}

#endif // USE_VI_LIB_IMPLEMENTATION_EMBEDDED_TESTS
#endif // USE_VI_LIB_IMPLEMENTATION
#endif // __VI_MEMORY__GROWTH_POLICY_H
