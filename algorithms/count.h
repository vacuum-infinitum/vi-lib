// Copyright (c) 2026 vacuum-infinitum
// SPDX-License-Identifier: MIT

#ifndef __VI_ALGORITHM__COUNT_H
#define __VI_ALGORITHM__COUNT_H

#include "iterator.h"

#define __alg_count_if(i, e, cond) \
({                                 \
  usize __c = 0;                   \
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
  alg_count_eq(b, e, v, mem_equal)


#if USE_VI_LIB_IMPLEMENTATION_EMBEDDED_TESTS

declare_implementation_embedded_test(alg_count)
{
  __test_alg_obj  set[] = { {1}, {2}, {1}, {2}, {1} };
  __test_alg_obj *b = set;
  __test_alg_obj *e = b + count_of(set);
  __test_alg_obj  t;
  usize           r;

  r = alg_count_if(b, e, o, { o->a == 0; });
  expect_eq(r, 0u);

  r = alg_count_if(b, e, o, { o->a == 1; });
  expect_eq(r, 3u);

  t.a = 2;
  r = alg_count_eq(b, e, &t, __test_alg_obj_eq);
  expect_eq(r, 2u);

  t.a = 1;
  r = alg_count_mem_eq(b, e, &t);
  expect_eq(r, 3u);
}

#endif // USE_VI_LIB_IMPLEMENTATION_EMBEDDED_TESTS
#endif // __VI_ALGORITHM__COUNT_H
