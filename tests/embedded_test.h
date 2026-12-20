// Copyright (c) 2026 vacuum-infinitum
// SPDX-License-Identifier: MIT

#ifndef __VI_TESTS__EMBEDDED_TEST_H
#define __VI_TESTS__EMBEDDED_TEST_H

#include "../compiler.h"

typedef void (* __embedded_test_fn)(void);

struct __embedded_test {
  char               const *module;
  __embedded_test_fn        function;
  char               const *function_name;
  char               const *source_file_path;
  u32                       source_file_line;
};

#define __embedded_tests_tag                          embedded_tests
#define __embedded_tests_section                      __section(STRFY(__embedded_tests_tag)) __used
#define __embedded_test_symbol(__module, __function)  PASTE(PASTE(__module, _embedded_test_), __function)

#define embedded_test(__module, __function)      \
  struct __embedded_test                         \
    __embedded_test_symbol(__module, __function) \
    __embedded_tests_section                     \
    __aligned(4) = {                             \
      .module           = #__module,             \
      .function         = &__function,           \
      .function_name    = #__function,           \
      .source_file_path = SRC_LOC_FILE_PATH,     \
      .source_file_line = SRC_LOC_FILE_LINE,     \
    }

#endif // __VI_TESTS__EMBEDDED_TEST_H
