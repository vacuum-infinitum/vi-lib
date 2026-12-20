// Copyright (c) 2026 vacuum-infinitum
// SPDX-License-Identifier: MIT

#ifndef __VI_COMPILER__BIT_H
#define __VI_COMPILER__BIT_H

#include "attributes.h"
#include "expressions.h"
#include "control_flow.h"

#if __has_builtin(__builtin_clzg)
# define bit_clz(n) __builtin_clzg(n)
#else
# define bit_clz(n)                         \
  _Generic((n),                             \
    unsigned int:       __builtin_clz(n),   \
    unsigned long:      __builtin_clzl(n),  \
    unsigned long long: __builtin_clzll(n))
#endif

#if __has_builtin(__builtin_stdc_bit_ceil)
# define bit_ceil(n) __builtin_stdc_bit_ceil(n)
#else
# define bit_ceil(n)   \
  (unlikely(n <= 1)    \
    ? ((type_of(n)) 1) \
    : ((type_of(n)) 2) << (bitsize_of(n) - 1 - bit_clz(n - 1)))
#endif

#if __has_builtin(__builtin_stdc_bit_floor)
# define bit_floor(n) __builtin_stdc_bit_floor(n)
#else
# define bit_floor(n)  \
  (unlikely(n == 0)    \
    ? ((type_of(n)) 0) \
    : ((type_of(n)) 1) << (bitsize_of(n) - 1 - bit_clz(n)))
#endif

#define __vi_rbit16(n)                              \
({                                                  \
  n = ((n >>  1) & 0x5555u) | ((n & 0x5555u) << 1); \
  n = ((n >>  2) & 0x3333u) | ((n & 0x3333u) << 2); \
  n = ((n >>  4) & 0x0F0Fu) | ((n & 0x0F0Fu) << 4); \
  n = ((n >>  8) & 0x00FFu) | ((n & 0x00FFu) << 8); \
  n;                                                \
})

#define __vi_rbit32(n)                                         \
({                                                             \
  n = ((n >>  1) & 0x55555555ul) | ((n & 0x55555555ul) <<  1); \
  n = ((n >>  2) & 0x33333333ul) | ((n & 0x33333333ul) <<  2); \
  n = ((n >>  4) & 0x0F0F0F0Ful) | ((n & 0x0F0F0F0Ful) <<  4); \
  n = ((n >>  8) & 0x00FF00FFul) | ((n & 0x00FF00FFul) <<  8); \
  n = ((n >> 16) & 0x0000FFFFul) | ((n & 0x0000FFFFul) << 16); \
  n;                                                           \
})

#define __vi_rbit64(n)                                                           \
({                                                                               \
  n = ((n >>  1) & 0x5555555555555555ull) | ((n & 0x5555555555555555ull) <<  1); \
  n = ((n >>  2) & 0x3333333333333333ull) | ((n & 0x3333333333333333ull) <<  2); \
  n = ((n >>  4) & 0x0F0F0F0F0F0F0F0Full) | ((n & 0x0F0F0F0F0F0F0F0Full) <<  4); \
  n = ((n >>  8) & 0x00FF00FF00FF00FFull) | ((n & 0x00FF00FF00FF00FFull) <<  8); \
  n = ((n >> 16) & 0x0000FFFF0000FFFFull) | ((n & 0x0000FFFF0000FFFFull) << 16); \
  n = ((n >> 32) & 0x00000000FFFFFFFFull) | ((n & 0x00000000FFFFFFFFull) << 32); \
  n;                                                                             \
})

static __always_inline unsigned int
__vi_rbit(unsigned int n)
{
#if UINT_WIDTH == 16
  return __vi_rbit16(n);
#else
  return __vi_rbit32(n);
#endif
}

static __always_inline unsigned long
__vi_rbitl(unsigned long n)
{
#if ULONG_WIDTH == 32
  return __vi_rbit32(n);
#else
  return __vi_rbit64(n);
#endif
}

static __always_inline unsigned long long
__vi_rbitll(unsigned long long n)
{
  return __vi_rbit64(n);
}

#define rbit(n)                         \
  _Generic((n),                         \
    unsigned int:       __vi_rbit(n),   \
    unsigned long:      __vi_rbitl(n),  \
    unsigned long long: __vi_rbitll(n))

#endif//__VI_COMPILER__BIT_H
