// Copyright (c) 2026 vacuum-infinitum
// SPDX-License-Identifier: MIT

#ifndef __VI_ALGORITHM__COUNT_H
#define __VI_ALGORITHM__COUNT_H

#include "iterator.h"

#define __alg_count_if(i, e, cond) \
({                                 \
  isize __c = 0;                   \
  __alg_assert_range(i, e);        \
  __alg_diag_push();               \
  for (; i != e; ++i)              \
    if ((cond))                    \
      ++__c;                       \
  __alg_diag_pop();                \
  (__c);                           \
})

#define __alg_once_count_if(x_i, b, __e, e, cond) \
({                                                \
  __auto x_i = (b);                               \
  __auto __e = (e);                               \
  __alg_count_if(x_i, __e, cond);                 \
})

#define __alg_once_count_eq(x_i, b, __e, e, __v, v, eq) \
({                                                      \
  __auto __v = (v);                                     \
  __alg_once_count_if(x_i, b, __e, e, eq(x_i, __v));    \
})

#define alg_count_if(b, e, x_i, cond) \
  __alg_once_count_if(x_i, b, UNISYM, e, cond)

#define alg_count_eq(b, e, v, eq) \
  __alg_once_count_eq(UNISYM, b, UNISYM, e, UNISYM, v, eq)

#define alg_count_mem_eq(b, e, v) \
  alg_count_eq(b, e, v, mem_eq)


#if USE_VI_LIB_IMPLEMENTATION_TESTS

static void
__test_alg_count()
{
  __test_alg_obj  set[] = { {1}, {2}, {1}, {2}, {1} };
  __test_alg_obj *b = set;
  __test_alg_obj *e = b + count_of(set);
  __test_alg_obj  t;
  usize           r;

  r = alg_count_if(b, e, o, { o->a == 0; });
  assert(r == 0);

  r = alg_count_if(b, e, o, { o->a == 1; });
  assert(r == 3);

  t.a = 2;
  r = alg_count_eq(b, e, &t, __test_alg_obj_eq);
  assert(r == 2);

  t.a = 1;
  r = alg_count_mem_eq(b, e, &t);
  assert(r == 3);
}
implementation_test(__test_alg_count);
#endif // USE_VI_LIB_IMPLEMENTATION_TESTS
#endif // __VI_ALGORITHM__COUNT_H
