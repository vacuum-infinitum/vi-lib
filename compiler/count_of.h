// Copyright (c) 2026 vacuum-infinitum
// SPDX-License-Identifier: MIT

#ifndef __VI_COMPILER__COUNT_OF_H
#define __VI_COMPILER__COUNT_OF_H

#include "size_of_data.h"
#include "type_traits.h"
#include "assert.h"

#define __enforce_static_array(x) \
  static_assert_expr(is_static_array(x), "static array expected")

#define __count_of_static_array(x) \
  (size_of_data_at(x) / (size_of_at(x)))

#define count_of_static_array(x) \
  (__count_of_static_array(x) + __enforce_static_array(x))

#define count_of_at(x)                     \
  constexpr_if(is_static_array(x),         \
               __count_of_static_array(x), \
               1)

#define count_of(x)                                    \
  constexpr_if(type_class_of(x) == type_class_pointer, \
               count_of_at(emplace_pointer_of(x)),     \
               1)

#include "../__implementation_config.h"
#if USE_VI_LIB_STATIC_TESTS

static inline void
__vi_test_count_of()
{
  int                      v;
  type_of(v)              *v_p;
  type_of(v)               v_a[42];

  struct { type_of(v) v; } s;
  type_of(s)              *s_p;
  type_of(s)               s_a[42];

  static_assert(count_of(v)   == 1,  "");
  static_assert(count_of(v_p) == 1,  "");
  static_assert(count_of(v_a) == 42, "");
  static_assert(count_of(s)   == 1,  "");
  static_assert(count_of(s_p) == 1,  "");
  static_assert(count_of(s_a) == 42, "");
}

#endif // USE_VI_LIB_STATIC_TESTS
#endif // __VI_COMPILER__COUNT_OF_H
