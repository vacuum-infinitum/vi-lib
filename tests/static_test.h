// Copyright (c) 2026 vacuum-infinitum
// SPDX-License-Identifier: MIT

#ifndef __VI_TESTS__STATIC_TEST_H
#define __VI_TESTS__STATIC_TEST_H

#include "../compiler/preprocessor.h"
#include "../compiler/attributes.h"
#include "../compiler/assert.h"       /* static_assert */

#define __static_test_fn_symbol(__module, __name, __id) \
  PASTE(PASTE(PASTE(__module, _static_test_fn_), __name), PASTE(_, __id))

#define __declare_static_test(__module, __name, __id) \
  __unused \
  static inline void \
  __static_test_fn_symbol(__module, __name, __id)(void)

#define declare_static_test(__module, __name) \
  __declare_static_test(__module, __name, __COUNTER__)

#endif // __VI_TESTS__STATIC_TEST_H
