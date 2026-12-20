// Copyright (c) 2026 vacuum-infinitum
// SPDX-License-Identifier: MIT

#ifndef __VI_COMPILER__TYPE_OF_DATA_H
#define __VI_COMPILER__TYPE_OF_DATA_H

#include "type_of.h"
#include "type_traits.h"

#define data_type(T) \
  type_of(0[make_pointer_v0(T)])

#define type_of_data(x) \
  data_type(type_of(x))


#include "../__implementation_config.h"
#if USE_VI_LIB_STATIC_TESTS
#include "assert.h"

static inline void
__test_type_of_data()
{
  unsigned char             v;
  unsigned char            *v_p;
  unsigned char             v_a[42];
  unsigned char             v_a_a[42][42];
  struct { type_of(v) v; }  s;
  type_of(s)               *s_p;
  type_of(s)                s_a[42];
  type_of(s)                s_a_a[42][42];

#define __sa_type_of_data(x, T)            \
  static_assert(is_compatible(             \
                &make_v0(type_of_data(x)), \
                &make_v0(T)), "")

  __sa_type_of_data(v,     type_of(v));
  __sa_type_of_data(v_p,   type_of(v));
  __sa_type_of_data(v_a,   type_of(v));
  __sa_type_of_data(v_a_a, type_of(v)[42]);
  __sa_type_of_data(s,     type_of(s));
  __sa_type_of_data(s_p,   type_of(s));
  __sa_type_of_data(s_a,   type_of(s));
  __sa_type_of_data(s_a_a, type_of(s)[42]);

#undef __sa_type_of_data
}
#endif // USE_VI_LIB_STATIC_TESTS
#endif // __VI_COMPILER__TYPE_OF_DATA_H
