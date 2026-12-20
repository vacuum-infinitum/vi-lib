// Copyright (c) 2026 vacuum-infinitum
// SPDX-License-Identifier: MIT

#ifndef __VI_COMPILER__MEMBER_OF_H
#define __VI_COMPILER__MEMBER_OF_H

#include "type_of.h"
#include "size_of.h"
#include "types.h"
#include "assert.h"
#include "values.h"
#include "type_traits.h"

#define member_of(px, member)     (px)->member
#define member_of_v(T, member)    member_of(null_v(T), member)
#define type_of_member(T, member) type_of(member_of_v(T, member))
#define size_of_member(T, member) size_of(member_of_v(T, member))

#ifndef offset_of
# define offset_of(T, member) \
  __builtin_offsetof(T, member)
#endif

#define _container_of(__px, px, T, member)                        \
({                                                                \
  __auto __px = (px);                                             \
  assert(__px != nullptr);                                        \
  static_assert(is_compatible_types(                              \
                  type_of_unqual(*__px),                          \
                  type_of_unqual(member_of_v(T, member)))         \
             || is_compatible_types(                              \
                  type_of_unqual(*__px), void),                   \
                "pointer type mismatch in container_of()");       \
  as(T *, as_bytes(__px) - offset_of(T, member));                 \
})

#define container_of(px, T, member)                               \
({                                                                \
  static_assert(is_compatible_types(                              \
                  type_of(*lval_pointer_of(px)),                  \
                  type_of_unqual(*lval_pointer_of(px))),          \
                "const qualifier discarded in container_of(); "   \
                "use container_of_const() instead");              \
  _container_of(UNISYM, px, T, member);                           \
})

#define container_of_const(ptr, T, member)                        \
  _Generic((ptr),                                                 \
    type_of(*lval_pointer_of(ptr)) const *:                       \
      as(T const *, _container_of(UNISYM, ptr, T, member)),       \
    default:                                                      \
      as(T       *, _container_of(UNISYM, ptr, T, member)))


#include "../__implementation/config.h"
#if USE_VI_LIB_IMPLEMENTATION_STATIC_TESTS
#include "../__implementation/static_test.h"

declare_implementation_static_test(member_of)
{
  typedef struct {
    u8  first;
    i32 second;
    u64 third[4];
  } _tmo_struct_t;

  __unused _tmo_struct_t       s        = {0};
  __unused _tmo_struct_t const sc       = {0};

  __unused i32                *p_mut    = &s.second;
  __unused i32 const          *p_const  = &sc.second;
  __unused void               *vp_mut   = &s.second;
  __unused void const         *vp_const = &sc.second;

  /* member_of_v / type_of_member / size_of_member */
  static_assert(is_compatible_types(type_of_member(_tmo_struct_t, first),  u8),     "");
  static_assert(is_compatible_types(type_of_member(_tmo_struct_t, second), i32),    "");
  static_assert(is_compatible_types(type_of_member(_tmo_struct_t, third),  u64[4]), "");

  static_assert(size_of_member(_tmo_struct_t, first)  == size_of(u8),     "");
  static_assert(size_of_member(_tmo_struct_t, second) == size_of(i32),    "");
  static_assert(size_of_member(_tmo_struct_t, third)  == size_of(u64[4]), "");

  /* offset_of */
  static_assert(offset_of(_tmo_struct_t, first)  == 0, "");
  static_assert(offset_of(_tmo_struct_t, second) >= size_of(u8), "");
  static_assert(offset_of(_tmo_struct_t, third)  >= offset_of(_tmo_struct_t, second) + size_of(i32), "");

  /* container_of (mutable member and void pointers) */
  static_assert(is_compatible_types(
    type_of(container_of(p_mut,  _tmo_struct_t, second)), _tmo_struct_t *), "");
  static_assert(is_compatible_types(
    type_of(container_of(vp_mut, _tmo_struct_t, second)), _tmo_struct_t *), "");

  /* container_of_const (preserves constness across typed and void pointers) */
  static_assert(is_compatible_types(
    type_of(container_of_const(p_mut,    _tmo_struct_t, second)), _tmo_struct_t *),       "");
  static_assert(is_compatible_types(
    type_of(container_of_const(p_const,  _tmo_struct_t, second)), _tmo_struct_t const *), "");
  static_assert(is_compatible_types(
    type_of(container_of_const(vp_mut,   _tmo_struct_t, second)), _tmo_struct_t *),       "");
  static_assert(is_compatible_types(
    type_of(container_of_const(vp_const, _tmo_struct_t, second)), _tmo_struct_t const *), "");
}

#endif // USE_VI_LIB_STATIC_TESTS
#endif // __VI_COMPILER__MEMBER_OF_H
