// Copyright (c) 2026 vacuum-infinitum
// SPDX-License-Identifier: MIT

#ifndef __VI_COMPILER__MEMBER_OF_H
#define __VI_COMPILER__MEMBER_OF_H

#include "type_of.h"
#include "size_of.h"
#include "types.h"
#include "assert.h"
#include "expressions.h"
#include "type_traits.h"

#define member_of(px, member)     (px)->member
#define member_of_v(T, member)    member_of(null_v(T), member)
#define type_of_member(T, member) type_of(member_of_v(T, member))
#define size_of_member(T, member) size_of(member_of_v(T, member))

#ifdef offsetof
# define offset_of(T, member) offsetof(T, member)
#else
# define offset_of(T, member) as_usize(&member_of_v(T, member))
#endif

#define _container_of(__px, px, T, member)                   \
({                                                           \
  __auto __px = (px);                                        \
  static_assert(is_compatible_types(                         \
                  type_of(*__px), type_of_member(T, member)) \
             || is_compatible_types(                         \
                  type_of(*__px), void),                     \
                "pointer type mismatch in container_of()");  \
  as(T *, as_bytes(__px) - offset_of(T, member));            \
})

#define container_of(px, T, member) \
  _container_of(UNISYM, px, T, member)

#define container_of_const(ptr, T, member)                                \
  _Generic((ptr),                                                         \
    type_of(0[ptr]) const *: as(T const *, container_of(ptr, T, member)), \
    default:                 as(T       *, container_of(ptr, T, member)))

#endif // __VI_COMPILER__MEMBER_OF_H
