// Copyright (c) 2026 vacuum-infinitum
// SPDX-License-Identifier: MIT

#ifndef __VI_COMPILER__VALUES_H
#define __VI_COMPILER__VALUES_H

#include "expressions.h"
#include "type_of.h"
#include "type_class.h"
#include "assert.h"

/* Evaluates to a zero-valued expression of scalar type `T`. */
#define zero_v(T) \
  ((T)(0))

/* Evaluates to a typed null pointer (`T *`) with `type_of(T) *` so function
    and array types (e.g. `void (void)`, `int [42]`) form valid pointer types. */
#define null_v(T) \
  zero_v(type_of(T) *)

/* Evaluates to a no-op `void` expression (useful as a placeholder branch in
    ternary operators, comma expressions, or macro expansions). */
#define noop() \
  zero_v(void)


/* Produces an unevaluated lvalue expression of non-void type `T` via typed dummy
    indirection (`(void *)1`). Intended strictly for unevaluated compile-time contexts
    (`type_of`, `size_of`, `_Generic`, `__builtin_classify_type`) without instantiating
    objects or triggering `-Wnull-dereference` in runtime expressions. */
#define lval_v(T) \
  (*((type_of(T) *)((void *)1)))

/* Produces an unevaluated lvalue of pointer/array type `T` if `T` already decays
    to `type_class_pointer` (`U *` or `U[N]`), or `type_of(T) *` otherwise. */
#define lval_pointer_v(T) \
  constexpr_if(type_class(T) == type_class_pointer, \
    lval_v(T), \
    lval_v(type_of(T) *))

#define lval_pointer_of(x) \
  lval_pointer_v(type_of(x))


/* Constructs a temporary compound-literal lvalue of type `T` initialized with
    `init_list` (automatic storage duration within the enclosing block). */
#define make_v(T, init_list...) \
  (T){ init_list }

/* Constructs a zero-initialized compound-literal lvalue of type `T`. */
#define make_v0(T) \
  make_v(T, 0)

#define _make_at(__px, px, init_list...)     \
({                                           \
  __auto __px = (px);                        \
  assert(__px != nullptr);                   \
  *__px = make_v(type_of(*__px), init_list); \
  __px;                                      \
})

/* Re-initializes the existing object pointed to by `px` in place via a compound
    literal of type `type_of(*px)` and returns `px`. Asserts `px != nullptr`. */
#define make_at(px, init_list...) \
  _make_at(UNISYM, px, init_list)

#endif // __VI_COMPILER__VALUES_H
