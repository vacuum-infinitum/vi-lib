// Copyright (c) 2026 vacuum-infinitum
// SPDX-License-Identifier: MIT

#ifndef __VI_COMPILER__ELEMENT_H
#define __VI_COMPILER__ELEMENT_H

#include "type_of.h"
#include "size_of.h"
#include "type_traits.h"

/* Unwraps one level of pointer (`T *`) or bounded array (`T[N]`) to its
    element type `T`; leaves non-pointer, non-array types unchanged. */
#define element_type(T) \
  type_of(*promote_to_lval_pointer_v(T))

#define element_type_of(x) \
  element_type(type_of(x))

/* Byte size of a single element of type `T`
    (unwraps one level of pointer `T *` or bounded array `T[N]`). */
#define element_size_v(T) \
  size_of(element_type(T))

#define element_size_of(x) \
  element_size_v(type_of(x))

#include "../__implementation/config.h"
#if USE_VI_LIB_IMPLEMENTATION_STATIC_TESTS
#include "../__implementation/static_test.h"
#include "type_traits.h"

declare_implementation_static_test(element)
{
  typedef unsigned short                _te_primitive_t;
  typedef struct { _te_primitive_t x;
                   _te_primitive_t y; } _te_composite_t;

  __unused _te_primitive_t         v             = {0};
  __unused _te_primitive_t  const  vc            = {0};
  __unused _te_primitive_t        *v_p           = {0};
  __unused _te_primitive_t  const *vc_p          = {0};
  __unused _te_primitive_t         v_a[42]       = {0};
  __unused _te_primitive_t  const  vc_a[42]      = {0};
  __unused _te_primitive_t       (*v_a_p)[42]    = {0};
  __unused _te_primitive_t         v_a_a[42][42] = {0};

  __unused _te_composite_t         s             = {0};
  __unused _te_composite_t  const  sc            = {0};
  __unused _te_composite_t        *s_p           = {0};
  __unused _te_composite_t  const *sc_p          = {0};
  __unused _te_composite_t         s_a[42]       = {0};
  __unused _te_composite_t  const  sc_a[42]      = {0};
  __unused _te_composite_t       (*s_a_p)[42]    = {0};
  __unused _te_composite_t         s_a_a[42][42] = {0};

#define __sa_element(x, T) \
  static_assert(compatible_types(element_type_of(x), T), ""); \
  static_assert(element_size_of(x) == size_of(T), "")

  __sa_element(v,     _te_primitive_t);
  __sa_element(vc,    _te_primitive_t const);
  __sa_element(v_p,   _te_primitive_t);
  __sa_element(vc_p,  _te_primitive_t const);
  __sa_element(v_a,   _te_primitive_t);
  __sa_element(vc_a,  _te_primitive_t const);
  __sa_element(v_a_p, _te_primitive_t[42]);
  __sa_element(v_a_a, _te_primitive_t[42]);

  __sa_element(s,     _te_composite_t);
  __sa_element(sc,    _te_composite_t const);
  __sa_element(s_p,   _te_composite_t);
  __sa_element(sc_p,  _te_composite_t const);
  __sa_element(s_a,   _te_composite_t);
  __sa_element(sc_a,  _te_composite_t const);
  __sa_element(s_a_p, _te_composite_t[42]);
  __sa_element(s_a_a, _te_composite_t[42]);

#undef __sa_element
}
#endif // USE_VI_LIB_IMPLEMENTATION_STATIC_TESTS
#endif // __VI_COMPILER__ELEMENT_H
