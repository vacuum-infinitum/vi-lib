// Copyright (c) 2026 vacuum-infinitum
// SPDX-License-Identifier: MIT

#ifndef __VI_ALGORITHM__EQUAL_H
#define __VI_ALGORITHM__EQUAL_H

#include "iterator.h"

#define __alg_equal_if(i1, e1, i2, e2, cond) \
({                                           \
  __label__ __return;                        \
  __alg_assert_range(i1, e1);                \
  __alg_assert_range(i2, e2);                \
  __alg_diag_push();                         \
  for (; i1 != e1 && i2 != e2; ++i1, ++i2)   \
    if (!(cond))                             \
      goto __return;                         \
  __alg_diag_pop();                          \
  __return:; i1 == e1 && i2 == e2;           \
})

#define __alg_mem_equal(b1, e1, b2, e2)           \
({                                                \
  __label__ __return;                             \
  __alg_assert_range(b1, e1);                     \
  __alg_assert_range(b2, e2);                     \
  isize __d1 = it_distance(b1, e1);               \
  isize __d2 = it_distance(b2, e2);               \
  bool  __r  = false;                             \
  if (__d1 != __d2)                               \
    goto __return;                                \
  __r = (__d1 == 0) || mem_equal_n(b1, b2, __d1); \
  __return:; __r;                                 \
})

#define __alg_once_equal_if(x_i1, b1, __e1, e1, \
                            x_i2, b2, __e2, e2, \
                            cond)               \
({                                              \
  __auto x_i1 = (b1);                           \
  __auto __e1 = (e1);                           \
  __auto x_i2 = (b2);                           \
  __auto __e2 = (e2);                           \
  __alg_equal_if(x_i1, __e1, x_i2, __e2, cond); \
})

#define __alg_once_equal(x_i1, b1, __e1, e1, \
                         x_i2, b2, __e2, e2, \
                         eq)                 \
  __alg_once_equal_if(x_i1, b1, __e1, e1,    \
                      x_i2, b2, __e2, e2,    \
                      eq(x_i1, x_i2))

#define __alg_once_mem_equal(__b1, b1, __e1, e1, \
                             __b2, b2, __e2, e2) \
({                                               \
  __auto __b1 = (b1);                            \
  __auto __e1 = (e1);                            \
  __auto __b2 = (b2);                            \
  __auto __e2 = (e2);                            \
  __alg_mem_equal(__b1, __e1, __b2, __e2);       \
})

#define alg_equal_if(b1, e1, b2, e2, x_i1, x_i2, cond) \
  __alg_once_equal_if(x_i1, b1, UNISYM, e1,            \
                      x_i2, b2, UNISYM, e2,            \
                      cond)

#define alg_equal(b1, e1, b2, e2, eq)      \
  __alg_once_equal(UNISYM, b1, UNISYM, e1, \
                   UNISYM, b2, UNISYM, e2, \
                   eq)

#define alg_mem_equal(b1, e1, b2, e2)          \
  __alg_once_mem_equal(UNISYM, b1, UNISYM, e1, \
                       UNISYM, b2, UNISYM, e2)


#if USE_VI_LIB_IMPLEMENTATION_EMBEDDED_TESTS

declare_implementation_embedded_test(alg_equal)
{
  __test_alg_obj set1[] = { {1}, {2}, {1}, {2}, {1} };
  __test_alg_obj set2[] = { {1}, {2}, {1}, {2}, {1} };
  __test_alg_obj set3[] = { {1}, {2}, {1}, {2}, {1}, {2} };
  __test_alg_obj set4[] = { {1}, {2}, {1} };
  __test_alg_obj set5[] = { {1}, {2}, {3}, {4}, {5} };
  bool           r;

  r = alg_equal_if(set1, set1 + count_of(set1),
                   set2, set2 + count_of(set2),
                   obj1, obj2, {
                     obj1->a == obj2->a;
                   });
  expect_true(r);

  r = alg_equal(set1, set1 + count_of(set1),
                set2, set2 + count_of(set2), __test_alg_obj_eq);
  expect_true(r);

  r = alg_mem_equal(set1, set1 + count_of(set1),
                    set2, set2 + count_of(set2));
  expect_true(r);

  r = alg_mem_equal(set1, set1 + count_of(set1),
                    set3, set3 + count_of(set3));
  expect_false(r);

  r = alg_mem_equal(set1, set1 + count_of(set1),
                    set4, set4 + count_of(set4));
  expect_false(r);

  r = alg_mem_equal(set1, set1 + count_of(set1),
                    set5, set5 + count_of(set5));
  expect_false(r);
}

#endif // USE_VI_LIB_IMPLEMENTATION_EMBEDDED_TESTS
#endif // __VI_ALGORITHM__EQUAL_H
