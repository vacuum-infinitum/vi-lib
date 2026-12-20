// Copyright (c) 2026 vacuum-infinitum
// SPDX-License-Identifier: MIT

#ifndef __VI_TESTS__IMPLEMENTATION_TEST_H
#define __VI_TESTS__IMPLEMENTATION_TEST_H

#include "../__implementation_config.h"
#if USE_VI_LIB_IMPLEMENTATION_TESTS
#include "embedded_test.h"

#define implementation_test(function) \
  embedded_test(vi_lib, function)

#endif // USE_VI_LIB_IMPLEMENTATION_TESTS
#endif // __VI_TESTS__IMPLEMENTATION_TEST_H
