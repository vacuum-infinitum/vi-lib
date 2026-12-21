// Copyright (c) 2026 vacuum-infinitum
// SPDX-License-Identifier: MIT

#ifndef __VI_TESTS__EMBEDDED_TESTS_PROCESSOR_H
#define __VI_TESTS__EMBEDDED_TESTS_PROCESSOR_H

#include "config.h"
#if USE_VI_LIB_IMPLEMENTATION
#include "embedded_test.h"
#include "../string.h"
#include "../utility/string_builder.h"

#include <setjmp.h>
#include <signal.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define __embedded_tests_start PASTE(__start_, __embedded_tests_tag)
#define __embedded_tests_stop  PASTE(__stop_,  __embedded_tests_tag)

extern struct __embedded_test __embedded_tests_start[] __weak;
extern struct __embedded_test __embedded_tests_stop[]  __weak;

struct __embedded_test_loc {
  char *abs_path;
  char *disp_str;
};

struct __embedded_test_ctx {
  struct __embedded_test const *test;
  usize                         test_index;
  usize                         failures;
  struct string_builder        *report;
  char                   const *cwd;
  usize                         cwd_len;
  bool                          use_links;
  sigjmp_buf                    jmp_env;
  volatile sig_atomic_t         active;
  volatile sig_atomic_t         caught_sig;
};

static thread_local struct __embedded_test_ctx __et_ctx;


/* Computes the test count via integer addresses (`uptr`) rather than direct
   pointer subtraction (`__stop - __start`):
    1. When zero tests are registered, the `__weak` section boundary symbols
       resolve to `nullptr`, where `nullptr - nullptr` is undefined behavior.
    2. Under `-flto -O3`, GCC and Clang treat `__start_*` and `__stop_*` as
       two distinct `extern` objects; subtracting pointers to unrelated objects
       violates C pointer provenance rules and can cause LTO to misoptimize
       the count or loop bounds. */
static always_inline usize
__embedded_tests_count(void)
{
  uptr const start = as_uptr(__embedded_tests_start);
  uptr const stop  = as_uptr(__embedded_tests_stop);
  if (!start || !stop || start >= stop)
    return 0;

  return as_usize(stop - start) / size_of(struct __embedded_test);
}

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

  /* find longest common prefix ending at a '/' boundary */
  usize common = 0;
  usize i      = 0;
  while (i < cwd_len && abs_path[i] != '\0' && cwd[i] == abs_path[i]) {
    if (cwd[i] == '/')
      common = i;
    ++i;
  }
  if (i == cwd_len && (abs_path[i] == '/' || abs_path[i] == '\0'))
    common = i;

  /* count remaining directory components in `cwd` after `common` */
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
    mem_copy(p, "../", 3);
    p += 3;
  }
  mem_copy(p, sfx, sfx_len + 1);
  return rel;
}

static void
__embedded_test_format_loc(char const *file_path, u32 line,
                           char **out_abs_path, char **out_disp_str)
{
  char       *abs_path = realpath(file_path, nullptr);
  char const *base     = abs_path ? abs_path : file_path;
  char       *rel_path = __embedded_test_rel_path(base, __et_ctx.cwd, __et_ctx.cwd_len);
  char const *disp     = rel_path ? rel_path : base;

  *out_abs_path = abs_path;
  *out_disp_str = strfmt("%s:%u", disp, line);
  mem_free(rel_path);
}

void
__embedded_test_fail(char const *file, u32 line,
                     char const *expr, char const *detail_fmt, ...)
{
  assert(__et_ctx.active && "expect_*/assert_* called outside of an active embedded test");

  ++__et_ctx.failures;
  if (!__et_ctx.report)
    return;

  char *abs_path = nullptr;
  char *disp_str = nullptr;
  __embedded_test_format_loc(file, line, &abs_path, &disp_str);

  char const *loc = disp_str ? disp_str : file;
  if (__et_ctx.use_links && abs_path) {
    discard(sb_append(__et_ctx.report,
                      "  [%zu] %s::%s (\033]8;;file://%s#%u\033\\%s\033]8;;\033\\):\n",
                      __et_ctx.test_index,
                      __et_ctx.test->module, __et_ctx.test->function_name,
                      abs_path, line, loc));
  } else {
    discard(sb_append(__et_ctx.report,
                      "  [%zu] %s::%s (%s):\n",
                      __et_ctx.test_index,
                      __et_ctx.test->module, __et_ctx.test->function_name,
                      loc));
  }

  discard(sb_append(__et_ctx.report, "      check : %s\n", expr));

  va_list ap;
  va_start(ap, detail_fmt);
  discard(sb_append(__et_ctx.report, "      info  : "));
  discard(sb_vappend(__et_ctx.report, detail_fmt, ap));
  discard(sb_append_char(__et_ctx.report, '\n'));
  va_end(ap);

  mem_free(abs_path);
  mem_free(disp_str);
}

void
__embedded_test_abort(void)
{
  assert(__et_ctx.active && "assert_* called outside of an active embedded test");
  __et_ctx.active = 0;
  siglongjmp(__et_ctx.jmp_env, 1);
}

static void
__embedded_test_sig_handler(int sig)
{
  if (__et_ctx.active) {
    __et_ctx.caught_sig = sig;
    __et_ctx.active      = 0;
    siglongjmp(__et_ctx.jmp_env, 1);
  }
  _Exit(128 + sig);
}

/* Hook invoked by the GCC/Clang UBSan runtime before printing its stack trace
   and calling `abort()` (when `UBSAN_OPTIONS=abort_on_error=1` is active).
    - Records an explicit `"UBSan"` entry in the failure report and returns
      normally (without `siglongjmp`ing) so UBSan finishes printing its full
      stack trace to `stderr` and raises `SIGABRT`, which `__embedded_test_sig_handler`
      then catches for test isolation.
    - Marked `__weak` so user code can provide its own strong definition of
      `__ubsan_on_report()` without multiple-definition linker errors, and
      `__used` so `-flto` retains the callback even though no C code calls it
      directly. */
__weak __used void
__ubsan_on_report(void);

__weak __used void
__ubsan_on_report(void)
{
  if (__et_ctx.active) {
    __embedded_test_fail(__et_ctx.test->source_file_path,
                         __et_ctx.test->source_file_line,
                         "UBSan", "undefined behavior detected");
  }
}

/* Isolates `sigsetjmp` in its own non-inlined stack frame so `siglongjmp`
   (triggered by `assert_*` or `SIGABRT`/`SIGSEGV`) cannot clobber local
   variables or loop registers in `__embedded_tests_processor` under `-O3`
   (`-Wclobbered`). */
static noinline void
__embedded_test_run_one(struct __embedded_test const *test)
{
  if (sigsetjmp(__et_ctx.jmp_env, 1) == 0) {
    __et_ctx.active = 1;
    test->function();
    __et_ctx.active = 0;
  }
}

static void __constructor(102)
__embedded_tests_processor(void)
{
  usize const cnt = __embedded_tests_count();
  if (!cnt)
    return;

  qsort(__embedded_tests_start, cnt, size_of(*__embedded_tests_start), __embedded_test_cmp);

  struct __embedded_test_loc *locs = mem_zalloc_n_v(struct __embedded_test_loc, cnt);
  if (!locs)
    return;

  char *cwd     = getcwd(nullptr, 0);
  usize cwd_len = cwd ? strlen(cwd) : 0;
  while (cwd_len > 0 && cwd[cwd_len - 1] == '/')
    --cwd_len;

  bool const use_color = isatty(STDERR_FILENO);
  bool const use_links = use_color;

  char const *c_pass  = use_color ? "\033[32m" : "";
  char const *c_fail  = use_color ? "\033[31m" : "";
  char const *c_reset = use_color ? "\033[0m"  : "";

  __et_ctx.cwd       = cwd;
  __et_ctx.cwd_len   = cwd_len;
  __et_ctx.use_links = use_links;

  i32 n_w = 0;
  for (usize c = cnt; c; c /= 10)
    ++n_w;

  i32 const stat_w = 4; /* "STAT" / "PASS" / "FAIL" */
  i32       mod_w  = 0;
  i32       fn_w   = 0;
  i32       loc_w  = 0;
  for (usize i = 0; i < cnt; ++i) {
    struct __embedded_test *test = __embedded_test_at(i);

    i32 m_len = as_i32(strlen(test->module));
    if (m_len > mod_w)
      mod_w = m_len;

    i32 f_len = as_i32(strlen(test->function_name));
    if (f_len > fn_w)
      fn_w = f_len;

    __embedded_test_format_loc(test->source_file_path, test->source_file_line,
                               &locs[i].abs_path, &locs[i].disp_str);
    if (locs[i].disp_str) {
      i32 l_len = as_i32(strlen(locs[i].disp_str));
      if (l_len > loc_w)
        loc_w = l_len;
    }
  }

  fn_w  = max(fn_w,  as_i32(static_strlen("Test Function")));
  loc_w = max(loc_w, as_i32(static_strlen("Source Location")));
  i32 const mod_pad = stat_w + n_w + fn_w + loc_w - mod_w + 8;

  struct string_builder table_sb;
  struct string_builder report_sb;
  bool const has_table  = (sb_ctor(&table_sb)  == 0);
  bool const has_report = (sb_ctor(&report_sb) == 0);
  __et_ctx.report       = has_report ? &report_sb : nullptr;

  struct sigaction sa_new, sa_old_abrt, sa_old_segv;
  mem_zero(&sa_new);
  sa_new.sa_handler = __embedded_test_sig_handler;
  sigemptyset(&sa_new.sa_mask);
  sigaction(SIGABRT, &sa_new, &sa_old_abrt);
  sigaction(SIGSEGV, &sa_new, &sa_old_segv);

  fprintf(stderr, "embedded tests...\n");
  if (has_table) {
    discard(sb_append(&table_sb, "| %*s | %*s | %*s | %*s |\n",
                      -stat_w, "STAT",
                       n_w,    "N",
                      -fn_w,   "Test Function",
                      -loc_w,  "Source Location"));
  }

  usize       pass_cnt = 0;
  usize       fail_cnt = 0;
  char const *last_mod = nullptr;
  for (usize i = 0; i < cnt; ++i) {
    struct __embedded_test *test     = __embedded_test_at(i);
    char             const *disp_str = locs[i].disp_str ? locs[i].disp_str : "";

    if (has_table && (!last_mod || strcmp(last_mod, test->module))) {
      i32 const dashes = mod_pad - as_i32(strlen(test->module)) + mod_w;
      discard(sb_append(&table_sb, "| %s ", test->module));
      for (i32 d = 0; d < dashes; ++d)
        discard(sb_append_char(&table_sb, '-'));
      discard(sb_append(&table_sb, " |\n"));
      last_mod = test->module;
    }

    __et_ctx.test       = test;
    __et_ctx.test_index = i + 1;
    __et_ctx.failures   = 0;
    __et_ctx.caught_sig = 0;

    __embedded_test_run_one(test);

    if (__et_ctx.caught_sig != 0) {
      int const sig = (int)(__et_ctx.caught_sig);
      ++__et_ctx.failures;
      if (__et_ctx.report) {
        discard(sb_append(__et_ctx.report,
                          "  [%zu] %s::%s (%s):\n"
                          "      crash : terminated by signal %d (%s)\n",
                          i + 1, test->module, test->function_name, disp_str,
                          sig, strsignal(sig)));
      }
    }

    bool const passed = (__et_ctx.failures == 0);
    if (passed)
      ++pass_cnt;
    else
      ++fail_cnt;

    if (has_table) {
      char const *stat_color = passed ? c_pass : c_fail;
      char const *stat_str   = passed ? "PASS" : "FAIL";

      if (use_links && locs[i].abs_path) {
        discard(sb_append(&table_sb,
                          "| %s%*s%s | %*zu | %*s | \033]8;;file://%s#%u\033\\%*s\033]8;;\033\\ |\n",
                          stat_color, -stat_w, stat_str, c_reset,
                          n_w,              i + 1,
                          -fn_w,            test->function_name,
                          locs[i].abs_path, test->source_file_line,
                          -loc_w,           disp_str));
      } else {
        discard(sb_append(&table_sb,
                          "| %s%*s%s | %*zu | %*s | %*s |\n",
                          stat_color, -stat_w, stat_str, c_reset,
                          n_w,    i + 1,
                          -fn_w,  test->function_name,
                          -loc_w, disp_str));
      }
    }

    mem_free(locs[i].abs_path);
    mem_free(locs[i].disp_str);
  }

  sigaction(SIGABRT, &sa_old_abrt, nullptr);
  sigaction(SIGSEGV, &sa_old_segv, nullptr);
  mem_free(locs);
  mem_free(cwd);

  if (has_table) {
    fwrite_sb(stderr, &table_sb);
    sb_dtor(&table_sb);
  }

  if (has_report) {
    struct string_view report_sv = sb_view(&report_sb);
    if (!sv_empty(&report_sv)) {
      fprintf(stderr, "\nfailures:\n");
      fwrite_sb(stderr, &report_sb);
    }
    sb_dtor(&report_sb);
  }

  fprintf(stderr, "...embedded tests (%zu passed, %zu failed)\n", pass_cnt, fail_cnt);

  if (fail_cnt > 0)
    exit(EXIT_FAILURE);
}

#endif // USE_VI_LIB_IMPLEMENTATION
#endif // __VI_TESTS__EMBEDDED_TESTS_PROCESSOR_H
