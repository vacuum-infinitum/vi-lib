// Copyright (c) 2026 vacuum-infinitum
// SPDX-License-Identifier: MIT

#ifndef __VI_ALGORITHM__RFIND_ANY_OF_H
#define __VI_ALGORITHM__RFIND_ANY_OF_H

#include "iterator.h"
#include "rfind.h"

#define __alg_rfind_any_of_if(b1, i1, b2, i2, cond) \
({                                                  \
  __label__ __return;                               \
  __auto    __e1 = i1;                              \
  __auto    __e2 = i2;                              \
  __alg_assert_range(b1, i1);                       \
  __alg_assert_range(b2, i2);                       \
  __alg_diag_push();                                \
  while (i1 != b1) {                                \
    --i1;                                           \
    i2 = __e2;                                      \
    if (__alg_rfind_if(b2, i2, cond) != __e2)       \
      goto __return;                                \
  }                                                 \
  i1 = __e1;                                        \
  __alg_diag_pop();                                 \
  __return:; i1;                                    \
})

#define __alg_once_rfind_any_of_if(__b1, b1, x_i1, e1, \
                                   __b2, b2, x_i2, e2, \
                                   cond)               \
({                                                     \
  __auto __b1 = (b1);                                  \
  __auto x_i1 = (e1);                                  \
  __auto __b2 = (b2);                                  \
  __auto x_i2 = (e2);                                  \
  __alg_rfind_any_of_if(__b1, x_i1, __b2, x_i2, cond); \
})

#define __alg_once_rfind_any_of_eq(__b1, b1, x_i1, e1, \
                                   __b2, b2, x_i2, e2, \
                                   eq)                 \
  __alg_once_rfind_any_of_if(UNISYM, b1, x_i1, e1,     \
                             UNISYM, b2, x_i2, e2,     \
                             eq(x_i1, x_i2))

#define alg_rfind_any_of_if(b1, e1, b2, e2, x_i1, x_i2, cond) \
  __alg_once_rfind_any_of_if(UNISYM, b1, x_i1, e1,            \
                             UNISYM, b2, x_i2, e2,            \
                             cond)

#define alg_rfind_any_of_eq(b1, e1, b2, e2, eq)      \
  __alg_once_rfind_any_of_eq(UNISYM, b1, UNISYM, e1, \
                             UNISYM, b2, UNISYM, e2, \
                             eq)

#define alg_rfind_any_of_mem_eq(b1, e1, b2, e2) \
  alg_rfind_any_of_eq(b1, e1, b2, e2, mem_eq)


#if USE_VI_LIB_IMPLEMENTATION_TESTS

static void
__test_alg_rfind_any_of()
{
  __test_alg_obj  set1[] = { {1}, {2}, {3}, {4}, {5},
                             {1}, {2}, {3}, {4}, {5},
                             {1}, {2}, {3}, {4}, {5} };
  __test_alg_obj  set2[] = { {2}, {4} };
  __test_alg_obj  set3[] = { {0}, {6} };
  __test_alg_obj *r;

  r = alg_rfind_any_of_if(set1, set1 + count_of(set1),
                          set2, set2 + count_of(set2),
                          obj1, obj2, {
                            obj1->a == obj2->a;
                          });
  assert(r == &set1[13]);

  r = alg_rfind_any_of_if(set1, set1 + count_of(set1),
                          set3, set3 + count_of(set3),
                          obj1, obj3, {
                            obj1->a == obj3->a;
                          });
  assert(r == set1 + count_of(set1));

  r = alg_rfind_any_of_eq(set1, set1 + count_of(set1),
                          set2, set2 + count_of(set2),
                          __test_alg_obj_eq);
  assert(r == &set1[13]);

  r = alg_rfind_any_of_mem_eq(set1, set1 + count_of(set1),
                              set2, set2 + count_of(set2));
  assert(r == &set1[13]);
}
implementation_test(__test_alg_rfind_any_of);

#endif // USE_VI_LIB_IMPLEMENTATION_TESTS
#endif // __VI_ALGORITHM__RFIND_ANY_OF_H
