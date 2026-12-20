// Copyright (c) 2026 vacuum-infinitum
// SPDX-License-Identifier: MIT

#ifndef __VI_COMPILER__SIZE_OF_DATA_H
#define __VI_COMPILER__SIZE_OF_DATA_H

#include "expressions.h"
#include "size_of.h"
#include "type_class.h"
#include "type_traits.h"

#define size_of_data_at(x)         \
  constexpr_if(is_static_array(x), \
               size_of(x),         \
               size_of_at(x))

#define size_of_data(x)                                \
  constexpr_if(type_class_of(x) == type_class_pointer, \
               size_of_data_at(make_pointer_of(x)),    \
               size_of(x))


#include "../__implementation_config.h"
#if USE_VI_LIB_STATIC_TESTS
#include "assert.h"

static inline void
__test_size_of_data()
{
  i32                      v;
  type_of(v)              *v_p;
  type_of(v)               v_a[42];

  struct { type_of(v) v; } s;
  type_of(s)              *s_p;
  type_of(s)               s_a[42];

  static_assert(size_of(v)    == size_of_data(v),   "");
  static_assert(size_of(v_p)  != size_of_data(v_p), "");
  static_assert(size_of(*v_p) == size_of_data(v_p), "");
  static_assert(size_of(v_a)  == size_of_data(v_a), "");
  static_assert(size_of(*v_a) != size_of_data(v_a), "");

  static_assert(size_of(s)    == size_of_data(s),   "");
  static_assert(size_of(s_p)  != size_of_data(s_p), "");
  static_assert(size_of(*s_p) == size_of_data(s_p), "");
  static_assert(size_of(s_a)  == size_of_data(s_a), "");
  static_assert(size_of(*s_a) != size_of_data(s_a), "");
}

#endif // USE_VI_LIB_STATIC_TESTS
#endif // __VI_COMPILER__SIZE_OF_DATA_H
