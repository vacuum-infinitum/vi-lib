// Copyright (c) 2026 vacuum-infinitum
// SPDX-License-Identifier: MIT

#ifndef __VI_ALGORITHM__RFIND_H
#define __VI_ALGORITHM__RFIND_H

#include "iterator.h"

#define __alg_rfind_if(b, i, cond) \
({                                 \
  __label__ __return;              \
  __auto    __e = i;               \
  __alg_assert_range(b, i);        \
  __alg_diag_push();               \
  while (i != b) {                 \
    --i;                           \
    if ((cond))                    \
      goto __return;               \
  }                                \
  i = __e;                         \
  __alg_diag_pop();                \
  __return:; i;                    \
})

#define __alg_rfind_if_not(b, i, cond) \
({                                     \
  __label__ __return;                  \
  __auto    __e = i;                   \
  __alg_assert_range(b, i);            \
  __alg_diag_push();                   \
  while (i != b) {                     \
    --i;                               \
    if (!(cond))                       \
      goto __return;                   \
  }                                    \
  i = __e;                             \
  __alg_diag_pop();                    \
  __return:; i;                        \
})


#define __alg_once_rfind_if(__b, b, x_i, e, cond) \
({                                                \
  __auto __b = (b);                               \
  __auto x_i = (e);                               \
  __alg_rfind_if(__b, x_i, cond);                 \
})

#define __alg_once_rfind_if_not(__b, b, x_i, e, cond) \
({                                                    \
  __auto __b = (b);                                   \
  __auto x_i = (e);                                   \
  __alg_rfind_if_not(__b, x_i, cond);                 \
})

#define __alg_once_rfind_eq(__b, b, x_i, e, __v, v, eq) \
({                                                      \
  __auto __v = (v);                                     \
  __alg_once_rfind_if(__b, b, x_i, e, eq(x_i, __v));    \
})


#define alg_rfind_if(b, e, x_i, cond) \
  __alg_once_rfind_if(UNISYM, b, x_i, e, cond)

#define alg_rfind_if_not(b, e, x_i, cond) \
  __alg_once_rfind_if_not(UNISYM, b, x_i, e, cond)

#define alg_rfind_eq(b, e, v, eq) \
  __alg_once_rfind_eq(UNISYM, b, UNISYM, e, UNISYM, v, eq)

#define alg_rfind_mem_eq(b, e, v) \
  alg_rfind_eq(b, e, v, mem_equal)


#if USE_VI_LIB_IMPLEMENTATION_EMBEDDED_TESTS

declare_implementation_embedded_test(alg_rfind)
{
  __test_alg_obj  set[] = { {1}, {2}, {3}, {4}, {5},
                            {1}, {2}, {3}, {4}, {5},
                            {1}, {2}, {3}, {4}, {5} };
  __test_alg_obj *b = set;
  __test_alg_obj *e = b + count_of(set);
  __test_alg_obj *r;
  __test_alg_obj  t;

  r = alg_rfind_if(b, e, o, { o->a == 0; });
  expect_eq(r, e);

  r = alg_rfind_if(b, e, o, { o->a == 3; });
  expect_eq(r, &set[12]);

  t.a = 5;
  r = alg_rfind_eq(b, e, &t, __test_alg_obj_eq);
  expect_eq(r, &set[14]);

  t.a = 2;
  r = alg_rfind_mem_eq(b, e, &t);
  expect_eq(r, &set[11]);
}

#endif // USE_VI_LIB_IMPLEMENTATION_EMBEDDED_TESTS
#endif // __VI_ALGORITHM__RFIND_H
