// Copyright (c) 2026 vacuum-infinitum
// SPDX-License-Identifier: MIT

#ifndef __VI_ALGORITHM__FIND_H
#define __VI_ALGORITHM__FIND_H

#include "iterator.h"

#define __alg_find_if(i, e, cond) \
({                                \
  __label__ __return;             \
  __alg_assert_range(i, e);       \
  __alg_diag_push();              \
  for (; i != e; ++i)             \
    if ((cond))                   \
      goto __return;              \
  __alg_diag_pop();               \
  __return:; i;                   \
})

#define __alg_find_if_not(i, e, cond) \
({                                    \
  __label__ __return;                 \
  __alg_assert_range(i, e);           \
  __alg_diag_push();                  \
  for (; i != e; ++i)                 \
    if (!(cond))                      \
      goto __return;                  \
  __alg_diag_pop();                   \
  __return:; i;                       \
})

#define __alg_once_find_if(x_i, b, __e, e, cond) \
({                                               \
  __auto x_i = (b);                              \
  __auto __e = (e);                              \
  __alg_find_if(x_i, __e, cond);                 \
})

#define __alg_once_find_if_not(x_i, b, __e, e, cond) \
({                                                   \
  __auto x_i = (b);                                  \
  __auto __e = (e);                                  \
  __alg_find_if_not(x_i, __e, cond);                 \
})

#define __alg_once_find_eq(x_i, b, __e, e, __v, v, eq) \
({                                                     \
  __auto __v = (v);                                    \
  __alg_once_find_if(x_i, b, __e, e, eq(x_i, __v));    \
})


#define alg_find_if(b, e, x_i, cond) \
  __alg_once_find_if(x_i, b, UNISYM, e, cond)

#define alg_find_if_not(b, e, x_i, cond) \
  __alg_once_find_if_not(x_i, b, UNISYM, e, cond)

#define alg_find_eq(b, e, v, eq) \
  __alg_once_find_eq(UNISYM, b, UNISYM, e, UNISYM, v, eq)

#define alg_find_mem_eq(b, e, v) \
  alg_find_eq(b, e, v, mem_equal)


#if USE_VI_LIB_IMPLEMENTATION_EMBEDDED_TESTS

declare_implementation_embedded_test(alg_find)
{
  __test_alg_obj  set[] = { {1}, {2}, {3}, {4}, {5},
                            {1}, {2}, {3}, {4}, {5},
                            {1}, {2}, {3}, {4}, {5} };
  __test_alg_obj *b = set;
  __test_alg_obj *e = b + count_of(set);
  __test_alg_obj *r;
  __test_alg_obj  t;

  r = alg_find_if(b, e, o, { o->a == 0; });
  expect_eq(r, e);

  r = alg_find_if(b, e, o, { o->a == 3; });
  expect_eq(r, &set[2]);

  t.a = 5;
  r = alg_find_eq(b, e, &t, __test_alg_obj_eq);
  expect_eq(r, &set[4]);

  t.a = 2;
  r = alg_find_mem_eq(b, e, &t);
  expect_eq(r, &set[1]);
}

#endif // USE_VI_LIB_IMPLEMENTATION_EMBEDDED_TESTS
#endif // __VI_ALGORITHM__FIND_H
