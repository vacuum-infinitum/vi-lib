// Copyright (c) 2026 vacuum-infinitum
// SPDX-License-Identifier: MIT

#ifndef __VI_ALGORITHM__CONTAINS_SUB_H
#define __VI_ALGORITHM__CONTAINS_SUB_H

#include "iterator.h"
#include "find_sub.h"

#define __alg_contains_sub_if(i1, e1, i2, e2, cond) \
({                                                  \
  __alg_find_sub_if(i1, e1, i2, e2, cond) != e1;    \
})

#define __alg_once_contains_sub_if(x_i1, b1, __e1, e1, \
                                   x_i2, b2, __e2, e2, \
                                   cond)               \
({                                                     \
  __auto x_i1 = (b1);                                  \
  __auto __e1 = (e1);                                  \
  __auto x_i2 = (b2);                                  \
  __auto __e2 = (e2);                                  \
  __alg_contains_sub_if(x_i1, __e1, x_i2, __e2, cond); \
})

#define __alg_once_contains_sub_eq(x_i1, b1, __e1, e1, \
                                   x_i2, b2, __e2, e2, \
                                   eq)                 \
  __alg_once_contains_sub_if(x_i1, b1, __e1, e1,       \
                             x_i2, b2, __e2, e2,       \
                             eq(x_i1, x_i2))


#define alg_contains_sub_if(b1, e1, b2, e2, x_i1, x_i2, cond) \
  __alg_once_contains_sub_if(x_i1, b1, UNISYM, e1,            \
                             x_i2, b2, UNISYM, e2,            \
                             cond)

#define alg_contains_sub_eq(b1, e1, b2, e2, eq)      \
  __alg_once_contains_sub_eq(UNISYM, b1, UNISYM, e1, \
                             UNISYM, b2, UNISYM, e2, \
                             eq)

#define alg_contains_sub_mem_eq(b1, e1, b2, e2) \
  alg_contains_sub_eq(b1, e1, b2, e2, mem_eq)


#if USE_VI_LIB_IMPLEMENTATION_TESTS

static void
__test_alg_contains_sub()
{
  __test_alg_obj  set1[] = { {1}, {2}, {3}, {4}, {5},
                             {1}, {2}, {3}, {4}, {5},
                             {1}, {2}, {3}, {4}, {5} };
  __test_alg_obj  set2[] = { {2}, {3}, {4} };
  __test_alg_obj  set3[] = { {4}, {2} };
  bool            r;

  r = alg_contains_sub_if(set1, set1 + count_of(set1),
                          set2, set2 + count_of(set2),
                          obj1, obj2, {
                            obj1->a == obj2->a;
                          });
  assert(r == true);

  r = alg_contains_sub_if(set1, set1 + count_of(set1),
                          set3, set3 + count_of(set3),
                          obj1, obj3, {
                            obj1->a == obj3->a;
                          });
  assert(r == false);

  r = alg_contains_sub_eq(set1, set1 + count_of(set1),
                          set2, set2 + count_of(set2),
                          __test_alg_obj_eq);
  assert(r == true);

  r = alg_contains_sub_mem_eq(set1, set1 + count_of(set1),
                              set2, set2 + count_of(set2));
  assert(r == true);
}
implementation_test(__test_alg_contains_sub);

#endif // USE_VI_LIB_IMPLEMENTATION_TESTS
#endif // __VI_ALGORITHM__CONTAINS_SUB_H
