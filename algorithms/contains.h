// Copyright (c) 2026 vacuum-infinitum
// SPDX-License-Identifier: MIT

#ifndef __VI_ALGORITHM__CONTAINS_H
#define __VI_ALGORITHM__CONTAINS_H

#include "iterator.h"
#include "find.h"

#define __alg_contains_if(i, e, cond) \
({                                    \
  __alg_find_if(i, e, cond) != e;     \
})

#define __alg_once_contains_if(b, __e, e, x_i, cond) \
({                                                   \
  __auto x_i = (b);                                  \
  __auto __e = (e);                                  \
  __alg_contains_if(x_i, __e, cond);                 \
})

#define __alg_contains_eq_impl(b, __e, e, __v, v, x_i, eq) \
({                                                         \
  __auto __v = (v);                                        \
  __alg_once_contains_if(b, __e, e, x_i, eq(x_i, __v));    \
})

#define alg_contains_if(b, e, x_i, cond) \
  __alg_once_contains_if(b, UNISYM, e, x_i, cond)

#define alg_contains_eq(b, e, v, eq) \
  __alg_contains_eq_impl(b, UNISYM, e, UNISYM, v, UNISYM, eq)

#define alg_contains_mem_eq(b, e, v) \
  alg_contains_eq(b, e, v, mem_eq)


#if USE_VI_LIB_IMPLEMENTATION_TESTS

static void
__test_alg_contains()
{
  __test_alg_obj  set[] = { {1}, {2}, {3}, {4}, {5} };
  __test_alg_obj  t;
  bool            r;

  t.a = 3;
  r = alg_contains_if(set, set + count_of(set),
                      obj, { obj->a == t.a; });
  assert(r == true);

  t.a = 0;
  r = alg_contains_if(set, set + count_of(set),
                      obj, { obj->a == t.a; });
  assert(r == false);

  t.a = 3;
  r = alg_contains_eq(set, set + count_of(set),
                      &t, __test_alg_obj_eq);
  assert(r == true);

  t.a = 5;
  r = alg_contains_mem_eq(set, set + count_of(set), &t);
  assert(r == true);
}
implementation_test(__test_alg_contains);

#endif // USE_VI_LIB_IMPLEMENTATION_TESTS
#endif // __VI_ALGORITHM__CONTAINS_H
