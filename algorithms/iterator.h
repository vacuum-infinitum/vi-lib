// Copyright (c) 2026 vacuum-infinitum
// SPDX-License-Identifier: MIT

#ifndef __VI_ALGORITHM__ITERATOR_H
#define __VI_ALGORITHM__ITERATOR_H

#include "../compiler.h"
#include "../memory.h"

#define __alg_diag_push() \
  __diag_push();          \
  __diag_ignore(clang, "-Wcompound-token-split-by-macro")

#define __alg_diag_pop()  \
  __diag_pop()

#define __alg_assert_range(b, e)       \
do {                                   \
  static_assert(compatible(b, e), ""); \
  assert((b) <= (e));                  \
} while (0)


#define it_distance(b, e) \
  ((isize)((e) - (b)))

#define it_advance_while(i, n, bound, cond) \
({                                          \
  __alg_diag_push();                        \
  while ((i) != (bound) && (cond)) {        \
    (i) += (n);                             \
  }                                         \
  __alg_diag_pop();                         \
  (i);                                      \
})

#define it_next_while(i, bound, cond) \
  it_advance_while(i, +1, bound, cond)

#define it_prev_while(i, bound, cond) \
  it_advance_while(i, -1, bound, cond)


#include "../__implementation/config.h"
#if USE_VI_LIB_IMPLEMENTATION_EMBEDDED_TESTS
#include "../__implementation/embedded_test.h"

typedef struct {
  i32 a;
} __test_alg_obj __unused;

__unused static bool
__test_alg_obj_eq(__test_alg_obj const *lhs, __test_alg_obj const *rhs)
{
  return lhs->a == rhs->a;
}

#endif // USE_VI_LIB_IMPLEMENTATION_EMBEDDED_TESTS
#endif // __VI_ALGORITHM__ITERATOR_H
