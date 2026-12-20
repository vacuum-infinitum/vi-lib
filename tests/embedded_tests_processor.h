// Copyright (c) 2026 vacuum-infinitum
// SPDX-License-Identifier: MIT

#ifndef __VI_TESTS__EMBEDDED_TESTS_PROCESSOR_H
#define __VI_TESTS__EMBEDDED_TESTS_PROCESSOR_H

#include "../__implementation_config.h"
#if USE_VI_LIB_IMPLEMENTATION
#include "embedded_test.h"
#include "../string.h"
#include <stdlib.h>
#include <stdio.h>

#define __embedded_tests_start PASTE(__start_, __embedded_tests_tag)
#define __embedded_tests_stop  PASTE(__stop_,  __embedded_tests_tag)

extern struct __embedded_test __embedded_tests_start[] __weak;
extern struct __embedded_test __embedded_tests_stop[]  __weak;

static __always_inline
size_t
__embedded_tests_count()
{
  return __embedded_tests_stop - __embedded_tests_start;
}

static __always_inline
struct __embedded_test *
__embedded_test_at(size_t i)
{
  return &__embedded_tests_start[i];
}

static int
__embedded_test_cmp(void const *arg1, void const *arg2)
{
  struct __embedded_test const *t1 = arg1;
  struct __embedded_test const *t2 = arg2;
  return strcmp(t1->module, t2->module);
}

static void __constructor(102)
__embedded_tests_processor()
{
  size_t const count = __embedded_tests_count();
  if (!count)
    return;

  qsort(__embedded_tests_start, count, size_of_at(__embedded_tests_start), __embedded_test_cmp);

  int n_len_max = 0;
  for (size_t c = count; c; c /= 10)
    ++n_len_max;

  int module_len_max          = 0;
  int function_name_len_max   = 0;
  int source_location_len_max = 0;
  int module_pad_len          = 0;
  for (size_t i = 0; i < count; ++i) {
    struct __embedded_test *test = __embedded_test_at(i);

    int module_len = strlen(test->module);
    if (module_len > module_len_max)
      module_len_max = module_len;

    int function_name_len = strlen(test->function_name);
    if (function_name_len > function_name_len_max)
      function_name_len_max = function_name_len;

    int source_location_len = snprintf(nullptr, 0, "%s:%u",
                                       test->source_file_path, test->source_file_line);
    if (source_location_len > source_location_len_max)
      source_location_len_max = source_location_len;
  }
  function_name_len_max   = max(function_name_len_max,   (int)(static_strlen("Test Function")));
  source_location_len_max = max(source_location_len_max, (int)(static_strlen("Source Location")));
  module_pad_len          = n_len_max + function_name_len_max + source_location_len_max - module_len_max + 5;

  fprintf(stderr, "embedded tests...\n");
  fprintf(stderr, "| %*s | %*s | %*s |\n",  n_len_max,               "N",
                                           -function_name_len_max,   "Test Function",
                                           -source_location_len_max, "Source Location");

  char *source_location_str = calloc_of_at(source_location_str, source_location_len_max + 1);
  if (!source_location_str)
    return;

  char const *last_module = nullptr;
  for (size_t i = 0; i < count; ++i) {
    struct __embedded_test *test = __embedded_test_at(i);

    if (!last_module || strcmp(last_module, test->module)) {
      fprintf(stderr, "| %*s %*.s |\n", -module_len_max, test->module, module_pad_len, "");
      last_module = test->module;
    }

    snprintf(source_location_str, source_location_len_max + 1, "%s:%u",
             test->source_file_path, test->source_file_line);

    fprintf(stderr, "| %*zu | %*s | %*s |\n",  n_len_max,               i + 1,
                                              -function_name_len_max,   test->function_name,
                                              -source_location_len_max, source_location_str);
    test->function();
  }
  free(source_location_str);
  fprintf(stderr, "...embedded tests\n");
}

#endif // USE_VI_LIB_IMPLEMENTATION

#endif // __VI_TESTS__EMBEDDED_TESTS_PROCESSOR_H
