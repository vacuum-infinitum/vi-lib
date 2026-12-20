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

#define member_of(x, member)      (x)->member
#define member_of_v(T, member)    member_of(null_v(T), member)
#define type_of_member(T, member) type_of(member_of_v(T, member))
#define size_of_member(T, member) size_of(member_of_v(T, member))

#ifdef offsetof
# define offset_of(T, member) offsetof(T, member)
#else
# define offset_of(T, member) ((usize)(&member_of_v(T, member)))
#endif

#define container_of(ptr, T, member)                          \
({                                                            \
  void *__xptr = (void *)(ptr);                               \
  static_assert(is_compatible(*(ptr), member_of_v(T, member)) \
             || is_compatible(*(ptr), void),                  \
                "pointer type mismatch in container_of()");   \
  ((T *)(as_bytes(__xptr) - offset_of(T, member)));           \
})

#define container_of_const(ptr, T, member)                                \
  _Generic((ptr),                                                         \
    type_of(*(ptr)) const *: ((T const *)(container_of(ptr, T, member))), \
    default:                 ((T       *)(container_of(ptr, T, member))))

#endif // __VI_COMPILER__MEMBER_OF_H
