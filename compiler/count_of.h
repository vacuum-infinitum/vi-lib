// Copyright (c) 2026 vacuum-infinitum
// SPDX-License-Identifier: MIT

#ifndef __VI_COMPILER__COUNT_OF_H
#define __VI_COMPILER__COUNT_OF_H

#include "size_of.h"
#include "assert.h"
#include "type_traits.h"

#define __enforce_bounded_array(x) \
  constexpr_assert( \
    is_bounded_array(x), \
    "bounded array (T[N]) expected")

#if (__STDC_VERSION__ > 202311L)
# define count_of(x) _Countof(x)
#else
# define count_of(x) \
  ((size_of(x) / size_of(*(x))) + __enforce_bounded_array(x))
#endif

#include "../__implementation/config.h"
#if USE_VI_LIB_IMPLEMENTATION_STATIC_TESTS
#include "../__implementation/static_test.h"

declare_implementation_static_test(count_of)
{
  typedef unsigned short                 _tco_primitive_t;
  typedef struct { _tco_primitive_t x;
                   _tco_primitive_t y; } _tco_composite_t;

  __unused _tco_primitive_t        v_a[42]       = {0};
  __unused _tco_primitive_t const  vc_a[42]      = {0};
  __unused _tco_primitive_t        v_a_a[16][42] = {0};

  __unused _tco_composite_t        s_a[42]       = {0};
  __unused _tco_composite_t const  sc_a[42]      = {0};
  __unused _tco_composite_t        s_a_a[16][42] = {0};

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
