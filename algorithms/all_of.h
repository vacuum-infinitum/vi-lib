// Copyright (c) 2026 vacuum-infinitum
// SPDX-License-Identifier: MIT

#ifndef __VI_ALGORITHM__ALL_OF_H
#define __VI_ALGORITHM__ALL_OF_H

#include "iterator.h"
#include "find.h"

#define __alg_all_of(i, e, cond)      \
({                                    \
  __alg_find_if_not(i, e, cond) == e; \
})

#define __alg_once_all_of(x_i, b, __e, e, cond) \
({                                              \
  __auto x_i = (b);                             \
  __auto __e = (e);                             \
  __alg_all_of(x_i, __e, cond);                 \
})

#define alg_all_of(b, e, x_i, cond) \
  __alg_once_all_of(x_i, b, UNISYM, e, cond)


#if USE_VI_LIB_IMPLEMENTATION_TESTS

static void
__test_alg_all_of()
{
  __test_alg_obj  set[] = { {1}, {2}, {3}, {4}, {5} };
  bool            r;

  r = alg_all_of(set, set + count_of(set),
                 obj, { obj->a > 0; });
  assert(r == true);

  r = alg_all_of(set, set + count_of(set),
                 obj, { obj->a < 3; });
  assert(r == false);
}
implementation_test(__test_alg_all_of);

#endif // USE_VI_LIB_IMPLEMENTATION_TESTS
#endif // __VI_ALGORITHM__ALL_OF_H
