// Copyright (c) 2026 vacuum-infinitum
// SPDX-License-Identifier: MIT

#ifndef __VI_ALGORITHM__FOR_EACH_H
#define __VI_ALGORITHM__FOR_EACH_H

#include "iterator.h"

#define __alg_for_each(i, e, expr) \
({                                 \
  __alg_assert_range(i, e);        \
  __alg_diag_push();               \
  for (; i != e; ++i)              \
    expr;                          \
  __alg_diag_pop();                \
  (i);                             \
})

#define __alg_once_for_each(x_i, b, __e, e, expr) \
({                                                \
  __auto x_i = (b);                               \
  __auto __e = (e);                               \
  __alg_for_each(x_i, __e, expr);                 \
})

#define __alg_once_for_each_n(x_i, b, __n, n, expr) \
({                                                  \
  __auto  x_i = (b);                                \
  isize   __n = (n);                                \
  __auto  __e = x_i + __n;                          \
  __alg_for_each(x_i, __e, expr);                   \
})

#define alg_for_each(b, e, x_i, expr) \
  __alg_once_for_each(x_i, b, UNISYM, e, expr)

#define alg_for_each_n(b, n, x_i, expr) \
  __alg_once_for_each_n(x_i, b, UNISYM, n, expr)


#if USE_VI_LIB_IMPLEMENTATION_TESTS

static void
__test_alg_for_each()
{
  __test_alg_obj  set[] = { {1}, {2}, {3}, {4}, {5} };
  __test_alg_obj *b = set;
  __test_alg_obj *e = b + count_of(set);
  __test_alg_obj *r;
  usize           n;
  i32             v;

  v = 0;
  r = alg_for_each(b, e, i, { v += i->a; });
  assert(r == e);
  assert(v == 15);

  n = 3;
  v = 0;
  r = alg_for_each_n(b, n, i, { v += i->a; });
  assert(r == (b + n));
  assert(v == 6);
}
implementation_test(__test_alg_for_each);

#endif // USE_VI_LIB_IMPLEMENTATION_TESTS
#endif // __VI_ALGORITHM__FOR_EACH_H
