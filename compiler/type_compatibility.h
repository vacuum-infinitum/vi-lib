// Copyright (c) 2026 vacuum-infinitum
// SPDX-License-Identifier: MIT

#ifndef __VI_COMPILER__TYPE_COMPATIBILITY_H
#define __VI_COMPILER__TYPE_COMPATIBILITY_H

#include "type_of.h"
#include "type_traits_primitives.h"

#if __has_builtin(__builtin_types_compatible_p)
/* not named as `same_types(T1, T2)` because `compatible types != same types`.
   read this: https://en.cppreference.com/w/c/language/compatible_type.html */
# define is_compatible_types(T1, T2) \
  __builtin_types_compatible_p(T1, T2)
#else
/* compares pointers `(T1 *)0` and `T2 *` so top-level cv-qualifiers,
   array bounds, function types, incomplete structs, and `void` are all
   preserved without lvalue conversion or compound-literal instantiation */
# define is_compatible_types(T1, T2) \
    _Generic((T1 *)0, T2 *: 1, default: 0)
#endif

#define compatible_types(T1, T2) \
  is_compatible_types(T1, T2)

#define compatible_as_pointer_types(T1, T2) \
  compatible_types(as_pointer_type(T1), as_pointer_type(T2))

#define compatible(x, y) \
  compatible_types(type_of(x), type_of(y))

#endif /* __VI_COMPILER__TYPE_COMPATIBILITY_H */
