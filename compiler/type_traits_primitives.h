// Copyright (c) 2026 vacuum-infinitum
// SPDX-License-Identifier: MIT

#ifndef __VI_COMPILER__TYPE_TRAITS_PRIMITIVES_H
#define __VI_COMPILER__TYPE_TRAITS_PRIMITIVES_H

#include "expressions.h"
#include "type_of.h"
#include "type_generics.h" /* _GenericVoidPtrOr */

typedef struct { int _; }
  ***** __ignored__t;

/* forms a valid pointer to T, properly handles function
   and array types (e.g. `void (void)`, `int [42]`, etc.) */
#define as_pointer_type(T) \
  type_of(T) *

/* evaluates to a zeroed expression of type `T`. */
#define zero_v(T) \
  ((T)0)

/* evaluates to a typed null pointer (`T *`) */
#define null_v(T) \
  zero_v(as_pointer_type(T))

#define lval_pointer_v(T) \
  ((as_pointer_type(T))(void *)1)

#define lval_ignored_v(T) \
  ((__ignored__t)1)

/* produces an unevaluated lvalue expression of non-void type `T` via typed dummy
   indirection (`(void *)1`).
   intended strictly for unevaluated compile-time contexts (`type_of`, `size_of`,
   `_Generic`, `__builtin_classify_type`, etc.) without instantiating objects or
   triggering `-Wnull-dereference` in runtime expressions. */
#define lval_v(T) \
  (*lval_pointer_v(T))

#define nonnull_lval_pointer_v(T) \
  _Generic(null_v(T) \
    , default    : lval_pointer_v(T) \
    , nullptr_t *: lval_ignored_v(T) \
  )

#define nonvoid_lval_pointer_v(T) \
  _Generic(null_v(T) \
    , default              : lval_pointer_v(T) \
    , void                *: lval_ignored_v(T) \
    , void const          *: lval_ignored_v(T) \
    , void       volatile *: lval_ignored_v(T) \
    , void const volatile *: lval_ignored_v(T) \
  )

#define nonvoid_nonnull_lval_pointer_v(T) \
  _Generic(null_v(T) \
    , default                   : lval_pointer_v(T) \
    , void                     *: lval_ignored_v(T) \
    , void      const          *: lval_ignored_v(T) \
    , void            volatile *: lval_ignored_v(T) \
    , void      const volatile *: lval_ignored_v(T) \
    , nullptr_t                *: lval_ignored_v(T) \
  )

#define nonvoid_lval_v(T)         (*nonvoid_lval_pointer_v(T))
#define nonnull_lval_v(T)         (*nonnull_lval_pointer_v(T))
#define nonnull_nonvoid_lval_v(T) (*nonvoid_nonnull_lval_pointer_v(T))

#endif // __VI_COMPILER__TYPE_TRAITS_PRIMITIVES_H