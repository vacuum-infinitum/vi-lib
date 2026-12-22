// Copyright (c) 2026 vacuum-infinitum
// SPDX-License-Identifier: MIT

#ifndef __VI_COMPILER__COUNT_OF_H
#define __VI_COMPILER__COUNT_OF_H

#include "size_of.h"
#include "assert.h"
#include "type_traits.h"

#define __enforce_bounded_array(px) \
  constexpr_assert(is_bounded_array(px), \
                   "bounded array (T[N]) expected")

#if (__STDC_VERSION__ > 202311L)
# define count_of(px) _Countof(px)
#else
# define count_of(px) \
  ((size_of(px) / (size_of(*(px)))) + __enforce_bounded_array(px))
#endif

#include "../__implementation/config.h"
#if USE_VI_LIB_IMPLEMENTATION_STATIC_TESTS
#include "../__implementation/static_test.h"

declare_implementation_static_test(count_of)
{
  typedef unsigned short                     _test_primitive_t;
  typedef struct { _test_primitive_t x, y; } _test_composite_t;

  __unused _test_primitive_t       *vp            = {0};
  __unused _test_primitive_t        v_a[42]       = {0};
  __unused _test_primitive_t const  vc_a[42]      = {0};
  __unused _test_primitive_t        v_a_a[16][42] = {0};

  __unused _test_composite_t        s_a[42]       = {0};
  __unused _test_composite_t const  sc_a[42]      = {0};
  __unused _test_composite_t        s_a_a[16][42] = {0};

  static_assert(count_of(v_a)     == 42, "");
  static_assert(count_of(vc_a)    == 42, "");
  static_assert(count_of(v_a_a)   == 16, "");
  static_assert(count_of(*v_a_a)  == 42, "");

  static_assert(count_of(s_a)     == 42, "");
  static_assert(count_of(sc_a)    == 42, "");
  static_assert(count_of(s_a_a)   == 16, "");
  static_assert(count_of(*s_a_a)  == 42, "");
}

#endif // USE_VI_LIB_IMPLEMENTATION_STATIC_TESTS
#endif // __VI_COMPILER__COUNT_OF_H
