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
#define __embedded_test_fn_symbol(__module, __name)   PASTE(PASTE(__module, _embedded_test_fn_), __name)
#define __embedded_test_obj_symbol(__module, __name)  PASTE(PASTE(__module, _embedded_test_),    __name)

#define declare_embedded_test(__module, __name)                                    \
  static void                                                                      \
  __attr_error("embedded test function '" #__name "' must not be called directly") \
  __embedded_test_fn_symbol(__module, __name)(void);                               \
  \
  static struct __embedded_test                                                    \
    __embedded_test_obj_symbol(__module, __name)                                   \
    __embedded_tests_section                                                       \
    __aligned(4) = {                                                               \
      .module           = #__module,                                               \
      .function         = &__embedded_test_fn_symbol(__module, __name),            \
      .function_name    = #__name,                                                 \
      .source_file_path = SRC_LOC_FILE_PATH,                                       \
      .source_file_line = SRC_LOC_FILE_LINE,                                       \
    };                                                                             \
  \
  static void                                                                      \
  __embedded_test_fn_symbol(__module, __name)(void)


#endif // __VI_TESTS__EMBEDDED_TEST_H
