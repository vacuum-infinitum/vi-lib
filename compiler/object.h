// Copyright (c) 2026 vacuum-infinitum
// SPDX-License-Identifier: MIT

#ifndef __VI_COMPILER__OBJECT_H
#define __VI_COMPILER__OBJECT_H

#include "expressions.h"
#include "type_of.h"
#include "size_of.h"
#include "assert.h"
#include "type_traits.h"

/* returns size of the target object/buffer referenced by pointer `T *` or array `T[N]`.
   fails at compile time if `px` is a non-pointer, non-array value (e.g. missing `&`). */
#define object_size_at(px) \
  size_of(constexpr_if( \
    is_bounded_array(px) \
    ,  (px) \
    , *(px) \
  ))

#include "../__implementation/config.h"
#if USE_VI_LIB_IMPLEMENTATION_STATIC_TESTS
#include "../__implementation/static_test.h"

declare_implementation_static_test(object_size)
{
  typedef unsigned short                     _test_primitive_t;
  typedef struct { _test_primitive_t x, y; } _test_composite_t;

  __unused _test_primitive_t        x = {0};
  __unused _test_primitive_t       *xp = {0};
  __unused _test_primitive_t const *xcp = {0};
  __unused _test_primitive_t        xa[42] = {0};
  __unused _test_primitive_t const  xca[42] = {0};
  __unused _test_primitive_t      (*xpa)[42] = {0};
  __unused _test_primitive_t        xaa[42][42] = {0};
  __unused _test_composite_t        y = {0};
  __unused _test_composite_t       *yp = {0};
  __unused _test_composite_t        ya[42] = {0};

  static_assert(object_size_at(xp)  == size_of(x), "");
  static_assert(object_size_at(xcp) == size_of(x), "");
  static_assert(object_size_at(xa)  == size_of(xa), "");
  static_assert(object_size_at(xca) == size_of(xca), "");
  static_assert(object_size_at(xpa) == size_of(xa), "");
  static_assert(object_size_at(xaa) == size_of(xaa), "");
  static_assert(object_size_at(yp)  == size_of(y), "");
  static_assert(object_size_at(ya)  == size_of(ya), "");
}

#endif // USE_VI_LIB_IMPLEMENTATION_STATIC_TESTS
#endif // __VI_COMPILER__OBJECT_H
