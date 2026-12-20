// Copyright (c) 2026 vacuum-infinitum
// SPDX-License-Identifier: MIT

#ifndef __VI_TESTS__EMBEDDED_TESTS_PROCESSOR_H
#define __VI_TESTS__EMBEDDED_TESTS_PROCESSOR_H

#include "../__implementation_config.h"
#if !USE_VI_LIB_IMPLEMENTATION
#include "embedded_test.h"
#include "../string.h"
#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>

#define __embedded_tests_start PASTE(__start_, __embedded_tests_tag)
#define __embedded_tests_stop  PASTE(__stop_,  __embedded_tests_tag)

extern struct __embedded_test __embedded_tests_start[] __weak;
extern struct __embedded_test __embedded_tests_stop[]  __weak;

struct __embedded_test_loc {
  char *abs_path;
  char *disp_str;
};

static always_inline usize
__embedded_tests_count(void)
{ return as_usize(__embedded_tests_stop - __embedded_tests_start); }

static always_inline struct __embedded_test *
__embedded_test_at(usize i)
{ return &__embedded_tests_start[i]; }

static i32
__embedded_test_cmp(void const *arg1, void const *arg2)
{
  struct __embedded_test const *t1 = arg1;
  struct __embedded_test const *t2 = arg2;
  return strcmp(t1->module, t2->module);
}

static char *
__embedded_test_rel_path(char const *abs_path, char const *cwd, usize cwd_len)
{
  if (!cwd || cwd_len == 0 || abs_path[0] != '/')
    return strdup(abs_path);

  /* Find longest common prefix ending at a '/' boundary */
  usize common = 0;
  usize i      = 0;
  while (i < cwd_len && abs_path[i] != '\0' && cwd[i] == abs_path[i]) {
    if (cwd[i] == '/')
      common = i;
    ++i;
  }
  if (i == cwd_len && (abs_path[i] == '/' || abs_path[i] == '\0'))
    common = i;

  /* Count remaining directory components in `cwd` after `common` */
  usize up_cnt = 0;
  for (usize j = common; j < cwd_len; ++j) {
    if (cwd[j] == '/')
      ++up_cnt;
  }

  char const *sfx     = (abs_path[common] == '/') ? (abs_path + common + 1) : (abs_path + common);
  usize       sfx_len = strlen(sfx);
  usize       out_len = (up_cnt * 3) + sfx_len;

  char *rel = malloc(out_len + 1);
  if (!rel)
    return nullptr;

  char *p = rel;
  for (usize k = 0; k < up_cnt; ++k) {
    memcpy(p, "../", 3);
    p += 3;
  }
  memcpy(p, sfx, sfx_len + 1);
  return rel;
}

static void __constructor(102)
__embedded_tests_processor(void)
{
  usize const cnt = __embedded_tests_count();
  if (!cnt)
    return;

  qsort(__embedded_tests_start, cnt, size_of(*__embedded_tests_start), __embedded_test_cmp);

  struct __embedded_test_loc *locs = calloc_n_v(struct __embedded_test_loc, cnt);
  if (!locs)
    return;

  char *cwd     = getcwd(nullptr, 0);
  usize cwd_len = cwd ? strlen(cwd) : 0;
  while (cwd_len > 0 && cwd[cwd_len - 1] == '/')
    --cwd_len;

  i32 n_w = 0;
  for (usize c = cnt; c; c /= 10)
    ++n_w;

  i32 mod_w = 0;
  i32 fn_w  = 0;
  i32 loc_w = 0;
  for (usize i = 0; i < cnt; ++i) {
    struct __embedded_test *test = __embedded_test_at(i);

    i32 m_len = as_i32(strlen(test->module));
    if (m_len > mod_w)
      mod_w = m_len;

    i32 f_len = as_i32(strlen(test->function_name));
    if (f_len > fn_w)
      fn_w = f_len;

    char       *abs_path = realpath(test->source_file_path, nullptr);
    char const *base     = abs_path ? abs_path : test->source_file_path;
    char       *rel_path = __embedded_test_rel_path(base, cwd, cwd_len);
    char const *disp     = rel_path ? rel_path : base;

    locs[i].abs_path = abs_path;
    locs[i].disp_str = strfmt("%s:%u", disp, test->source_file_line);
    free(rel_path);

    if (locs[i].disp_str) {
      i32 l_len = as_i32(strlen(locs[i].disp_str));
      if (l_len > loc_w)
        loc_w = l_len;
    }
  }
  free(cwd);

  fn_w  = max(fn_w,  as_i32(static_strlen("Test Function")));
  loc_w = max(loc_w, as_i32(static_strlen("Source Location")));
  i32 const mod_pad = n_w + fn_w + loc_w - mod_w + 5;

  bool const use_links = isatty(STDERR_FILENO);

  fprintf(stderr, "embedded tests...\n");
  fprintf(stderr, "| %*s | %*s | %*s |\n",  n_w,   "N",
                                           -fn_w,  "Test Function",
                                           -loc_w, "Source Location");

  char const *last_mod = nullptr;
  for (usize i = 0; i < cnt; ++i) {
    struct __embedded_test *test     = __embedded_test_at(i);
    char             const *disp_str = locs[i].disp_str ? locs[i].disp_str : "";

    if (!last_mod || strcmp(last_mod, test->module)) {
      fprintf(stderr, "| %*s %*.s |\n", -mod_w, test->module, mod_pad, "");
      last_mod = test->module;
    }

    if (use_links && locs[i].abs_path) {
      fprintf(stderr, "| %*zu | %*s | \033]8;;file://%s#%u\033\\%*s\033]8;;\033\\ |\n",
              n_w,              i + 1,
              -fn_w,            test->function_name,
              locs[i].abs_path, test->source_file_line,
              -loc_w,           disp_str);
    } else {
      fprintf(stderr, "| %*zu | %*s | %*s |\n",
              n_w,    i + 1,
              -fn_w,  test->function_name,
              -loc_w, disp_str);
    }

    free(locs[i].abs_path);
    free(locs[i].disp_str);
    test->function();
  }
  free(locs);
  fprintf(stderr, "...embedded tests\n");
}

#endif // USE_VI_LIB_IMPLEMENTATION

#endif // __VI_TESTS__EMBEDDED_TESTS_PROCESSOR_H
