#ifndef __VI_TESTS__IMPLEMENTATION_TESTS_PROCESSOR_H
#define __VI_TESTS__IMPLEMENTATION_TESTS_PROCESSOR_H

#include "../__implementation_config.h"
#if USE_VI_LIB_IMPLEMENTATION_TESTS
#include "../compiler.h"

#define __implementation_tests_start PASTE(__start_, __implementation_tests_tag)
#define __implementation_tests_stop  PASTE(__stop_,  __implementation_tests_tag)

extern struct __implementation_test __implementation_tests_start[] __weak;
extern struct __implementation_test __implementation_tests_stop[]  __weak;

static __always_inline size_t
__implementation_tests_count()
{
  return __implementation_tests_stop - __implementation_tests_start;
}

static __always_inline struct __implementation_test *
__implementation_test_at(size_t i)
{
  return &__implementation_tests_start[i];
}

static void
__constructor(101)
__implementation_tests_processor()
{
  size_t const count = __implementation_tests_count();
  if (!count) {
    fprintf(stderr, "WARNING: implementation tests are enabled but none found\n");
    return;
  }

  int n_len_max = 0;
  for (size_t c = count; c; c /= 10)
    ++n_len_max;

  int func_len_max = 0;
  int file_len_max = 0;
  for (size_t i = 0; i < count; ++i) {
    struct __implementation_test *test = __implementation_test_at(i);

    int func_len = strlen(test->func_name);
    if (func_len > func_len_max)
      func_len_max = func_len;

    int file_len = snprintf(nullptr, 0, "%s:%u", test->file_path,
                                                 test->file_line);
    if (file_len > file_len_max)
      file_len_max = file_len;
  }
  func_len_max = max(func_len_max, (int)(size_of("Test Function") - 1));
  file_len_max = max(file_len_max, (int)(size_of("Source Location") - 1));

  fprintf(stderr, "vi-lib implementation tests...\n");
  fprintf(stderr, "| %*s | %*s | %*s |\n",  n_len_max,    "N",
                                           -func_len_max, "Test Function",
                                           -file_len_max, "Source Location");

  char *file_str = calloc(file_len_max, 1);
  for (size_t i = 0; i < count; ++i) {
    struct __implementation_test *test = __implementation_test_at(i);

    snprintf(file_str, file_len_max + 1, "%s:%u", test->file_path,
                                                  test->file_line);

    fprintf(stderr, "| %*zu | %*s | %*s |\n",  n_len_max,    i + 1,
                                              -func_len_max, test->func_name,
                                              -file_len_max, file_str);
    test->func();
  }
  fprintf(stderr, "...vi-lib implementation tests\n");
}

#undef __implementation_tests_stop
#undef __implementation_tests_start

#endif // USE_VI_LIB_IMPLEMENTATION_TESTS
#endif // __VI_TESTS__IMPLEMENTATION_TESTS_PROCESSOR_H
