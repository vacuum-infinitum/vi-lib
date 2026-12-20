// Copyright (c) 2026 vacuum-infinitum
// SPDX-License-Identifier: MIT

#ifndef __VI_COMPILER__COUNT_OF_H
#define __VI_COMPILER__COUNT_OF_H

#include "size_of.h"
#include "assert.h"
#include "type_traits.h"

#define __enforce_static_array(x) \
  static_assert_expr(is_static_array(x), "static array expected")

#if (__STDC_VERSION__ > 202311L)
# define count_of(x) _Countof(x)
#else
# define count_of(x) \
  ((size_of(x) / size_of_at(x)) + __enforce_static_array(x))
#endif

#include "../__implementation_config.h"
#if USE_VI_LIB_STATIC_TESTS

static inline void
__vi_test_count_of()
{
  i32                      v;
  struct { type_of(v) v; } s;
  type_of(v)               v_a[42];
  type_of(s)               s_a[42];

  static_assert(count_of(v_a) == 42, "");
  static_assert(count_of(s_a) == 42, "");
}

#endif // USE_VI_LIB_STATIC_TESTS
#endif // __VI_COMPILER__COUNT_OF_H
