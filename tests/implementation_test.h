#ifndef __VI_TESTS__IMPLEMENTATION_TEST_H
#define __VI_TESTS__IMPLEMENTATION_TEST_H

#include "../__implementation_config.h"
#if USE_VI_LIB_IMPLEMENTATION_TESTS
#include "../compiler.h"

typedef void (* __implementation_test_f)(void);

struct __implementation_test {
  __implementation_test_f  func;
  char const              *func_name;
  char const              *file_path;
  u32                      file_line;
};

#define __implementation_tests_tag         implementation_tests
#define __implementation_tests_section     __section(STRFY(__implementation_tests_tag)) __used
#define __implementation_test_symbol(test) UNIQUE(PASTE(PASTE(test__, test), _))

#define implementation_test(test)       \
  struct __implementation_test          \
    __implementation_test_symbol(test)  \
    __implementation_tests_section = {  \
      .func      = &test,               \
      .func_name = #test,               \
      .file_path = SRC_LOC_FILE_PATH,   \
      .file_line = SRC_LOC_FILE_LINE,   \
    }

#endif // USE_VI_LIB_IMPLEMENTATION_TESTS
#endif // __VI_TESTS__IMPLEMENTATION_TEST_H
