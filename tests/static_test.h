// Copyright (c) 2026 vacuum-infinitum
// SPDX-License-Identifier: MIT

#ifndef __VI_TESTS__STATIC_TEST_H
#define __VI_TESTS__STATIC_TEST_H

#include "../__implementation_config.h"
#if USE_VI_LIB_STATIC_TESTS
#include "../compiler/attributes.h"
#include "../compiler/assert.h"

#define declare_static_test(test_name) \
  static inline void \
  __unused \
  __attr_error("static test function '"#test_name"' must not be called") \
  __static_test_##test_name(void)

#endif // USE_VI_LIB_STATIC_TESTS
#endif // __VI_TESTS__STATIC_TEST_H
