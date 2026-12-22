// Copyright (c) 2026 vacuum-infinitum
// SPDX-License-Identifier: MIT

#ifndef __VI_COMPILER__COMPOUND_LITERAL_H
#define __VI_COMPILER__COMPOUND_LITERAL_H

#include "type_of.h"
#include "assert.h"

/* constructs a temporary compound-literal lvalue of type `T` initialized with
   `init_list` (automatic storage duration within the enclosing block). */
#define make_v(T, init_list...) \
  (T){ init_list }

/* constructs a zero-initialized compound-literal lvalue of type `T`. */
#define make_v0(T) \
  make_v(T, 0)

#define _make_at(__px, px, init_list...)     \
({                                           \
  __auto __px = (px);                        \
  assert(__px != nullptr);                   \
  *__px = make_v(type_of(*__px), init_list); \
  __px;                                      \
})

/* re-initializes the existing object pointed to by `px` in place via a compound
   literal of type `type_of(*px)` and returns `px`. Asserts `px != nullptr`. */
#define make_at(px, init_list...) \
  _make_at(UNISYM, px, init_list)

#endif // __VI_COMPILER__COMPOUND_LITERAL_H
