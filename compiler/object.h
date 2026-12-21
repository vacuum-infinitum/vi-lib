// Copyright (c) 2026 vacuum-infinitum
// SPDX-License-Identifier: MIT

#ifndef __VI_COMPILER__OBJECT_H
#define __VI_COMPILER__OBJECT_H

#include "expressions.h"
#include "type_of.h"
#include "size_of.h"
#include "values.h"
#include "type_traits.h"

/* Byte size of the underlying object for type `T`
    (`sizeof(T)` for values/bounded arrays, `sizeof(*T)` for pointers). */
#define object_size_v(T) \
  size_of( \
    constexpr_if( \
      is_bounded_array_type(T) \
      , lval_v(T) \
      , *promote_to_lval_pointer_v(T) \
    ) \
  )

#define object_size_of(x) \
  object_size_v(type_of(x))

/* Byte size of the target object/buffer referenced by pointer `T *` or array `T[N]`.
    Fails at compile time if `px` is a non-pointer, non-array value (e.g. missing `&`). */
#define object_size_at(px) \
  size_of(constexpr_if(is_bounded_array(px), px, *(px)))

#include "../__implementation/config.h"
#if USE_VI_LIB_IMPLEMENTATION_STATIC_TESTS
#include "../__implementation/static_test.h"

declare_implementation_static_test(object_size)
{
  typedef unsigned short                 _tos_primitive_t;
  typedef struct { _tos_primitive_t x;
                   _tos_primitive_t y; } _tos_composite_t;

  __unused _tos_primitive_t         v             = {0};
  __unused _tos_primitive_t  const  vc            = {0};
  __unused _tos_primitive_t        *v_p           = {0};
  __unused _tos_primitive_t  const *vc_p          = {0};
  __unused _tos_primitive_t         v_a[42]       = {0};
  __unused _tos_primitive_t  const  vc_a[42]      = {0};
  __unused _tos_primitive_t       (*v_a_p)[42]    = {0};
  __unused _tos_primitive_t         v_a_a[42][42] = {0};

  __unused _tos_composite_t         s             = {0};
  __unused _tos_composite_t  const  sc            = {0};
  __unused _tos_composite_t        *s_p           = {0};
  __unused _tos_composite_t  const *sc_p          = {0};
  __unused _tos_composite_t         s_a[42]       = {0};
  __unused _tos_composite_t  const  sc_a[42]      = {0};
  __unused _tos_composite_t       (*s_a_p)[42]    = {0};
  __unused _tos_composite_t         s_a_a[42][42] = {0};

  static_assert(object_size_of(v)     == size_of(v),     "");
  static_assert(object_size_of(vc)    == size_of(vc),    "");
  static_assert(object_size_of(v_p)   == size_of(v),     "");
  static_assert(object_size_of(vc_p)  == size_of(vc),    "");
  static_assert(object_size_of(v_a)   == size_of(v_a),   "");
  static_assert(object_size_of(vc_a)  == size_of(vc_a),  "");
  static_assert(object_size_of(v_a_p) == size_of(v_a),   "");
  static_assert(object_size_of(v_a_a) == size_of(v_a_a), "");

  static_assert(object_size_of(s)     == size_of(s),     "");
  static_assert(object_size_of(sc)    == size_of(sc),    "");
  static_assert(object_size_of(s_p)   == size_of(s),     "");
  static_assert(object_size_of(sc_p)  == size_of(sc),    "");
  static_assert(object_size_of(s_a)   == size_of(s_a),   "");
  static_assert(object_size_of(sc_a)  == size_of(sc_a),  "");
  static_assert(object_size_of(s_a_p) == size_of(s_a),   "");
  static_assert(object_size_of(s_a_a) == size_of(s_a_a), "");

  static_assert(object_size_at(v_p)   == size_of(v),     "");
  static_assert(object_size_at(vc_p)  == size_of(vc),    "");
  static_assert(object_size_at(v_a)   == size_of(v_a),   "");
  static_assert(object_size_at(vc_a)  == size_of(vc_a),  "");
  static_assert(object_size_at(v_a_p) == size_of(v_a),   "");
  static_assert(object_size_at(v_a_a) == size_of(v_a_a), "");

  static_assert(object_size_at(s_p)   == size_of(s),     "");
  static_assert(object_size_at(sc_p)  == size_of(sc),    "");
  static_assert(object_size_at(s_a)   == size_of(s_a),   "");
  static_assert(object_size_at(sc_a)  == size_of(sc_a),  "");
  static_assert(object_size_at(s_a_p) == size_of(s_a),   "");
  static_assert(object_size_at(s_a_a) == size_of(s_a_a), "");
}


#endif // USE_VI_LIB_IMPLEMENTATION_STATIC_TESTS
#endif // __VI_COMPILER__OBJECT_H
