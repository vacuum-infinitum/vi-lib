// Copyright (c) 2026 vacuum-infinitum
// SPDX-License-Identifier: MIT

#ifndef __VI_ALGORITHM__NONE_OF_H
#define __VI_ALGORITHM__NONE_OF_H

#include "iterator.h"
#include "find.h"

#define __alg_none_of(i, e, cond) \
({                                \
  __alg_find_if(i, e, cond) == e; \
})

#define __alg_once_none_of(x_i, b, __e, e, cond) \
({                                               \
  __auto x_i = (b);                              \
  __auto __e = (e);                              \
  __alg_none_of(x_i, __e, cond);                 \
})

#define alg_none_of(b, e, x_i, cond) \
  __alg_once_none_of(x_i, b, UNISYM, e, cond)


#if USE_VI_LIB_IMPLEMENTATION_EMBEDDED_TESTS

declare_implementation_embedded_test(alg_none_of)
{
  __test_alg_obj set[] = { {1}, {2}, {3}, {4}, {5} };
  bool           r;

  r = alg_none_of(set, set + count_of(set),
                  obj, { obj->a < 1; });
  expect_true(r);

  r = alg_none_of(set, set + count_of(set),
                  obj, { obj->a > 3; });
  expect_false(r);
}

#endif // USE_VI_LIB_IMPLEMENTATION_EMBEDDED_TESTS
#endif // __VI_ALGORITHM__NONE_OF_H
