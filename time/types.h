// Copyright (c) 2026 vacuum-infinitum
// SPDX-License-Identifier: MIT
//
// Time duration types (`time_unit_*_t`), `struct timespec` aliases (`time_spec_*_t`),
// resolution-specific conversions (`s`, `ms`, `us`, `ns`), and normalized
// `time_spec_t` comparison & arithmetic helpers.

#ifndef __VI_TIME__TYPES_H
#define __VI_TIME__TYPES_H

#include "../compiler.h"

#include <time.h>

/* `e[x]pand` macros for time unit resolutions over __expand_tu_res(res, args...) */
#define __expand_tu_res_s(args...)  __expand_tu_res(s,  ##args)
#define __expand_tu_res_ms(args...) __expand_tu_res(ms, ##args)
#define __expand_tu_res_us(args...) __expand_tu_res(us, ##args)
#define __expand_tu_res_ns(args...) __expand_tu_res(ns, ##args)

#define __expand_tu_res_sub(args...) \
  __expand_tu_res_ms(args) \
  __expand_tu_res_us(args) \
  __expand_tu_res_ns(args)

#define __expand_tu_res_all(args...) \
  __expand_tu_res_s(args) \
  __expand_tu_res_sub(args)

/* `struct timespec` & field aliases (`s`, `ms`, `us`, `ns`) */
typedef struct timespec                     time_spec_t;
typedef type_of_member(time_spec_t, tv_sec)  time_spec_s_t;
typedef type_of_member(time_spec_t, tv_nsec) time_spec_ms_t;
typedef type_of_member(time_spec_t, tv_nsec) time_spec_us_t;
typedef type_of_member(time_spec_t, tv_nsec) time_spec_ns_t;

/* scalar duration unit types
   (`s`, `ms`, `us`, `ns`)  // years     | month     | days      | minutes   | seconds   */
typedef u64 time_unit_s_t;  /* ~5.85e+11 | ~7.01e+12 | ~2.14e+14 | ~3.07e+17 | ~1.84e+19 */
typedef u64 time_unit_ms_t; /* ~5.85e+08 | ~7.01e+09 | ~2.14e+11 | ~3.07e+14 | ~1.84e+16 */
typedef u64 time_unit_us_t; /* ~5.85e+05 | ~7.01e+06 | ~2.14e+08 | ~3.07e+11 | ~1.84e+13 */
typedef u64 time_unit_ns_t; /* ~5.85e+02 | ~7.01e+03 | ~2.14e+05 | ~3.07e+08 | ~1.84e+10 */

/* unit scaling factors relative to 1 second */
#define time_unit_factor_s  1
#define time_unit_factor_ms 1000
#define time_unit_factor_us 1000000
#define time_unit_factor_ns 1000000000

/* internal resolution token helpers (`res` == `s` | `ms` | `us` | `ns`) */
#define __time_spec_type(res)   PASTE(PASTE(time_spec_, res), _t)
#define __time_unit_type(res)   PASTE(PASTE(time_unit_, res), _t)
#define __time_unit_factor(res) PASTE(time_unit_factor_, res)

#define __time_unit_to_spec_tv_sec(res, tu) \
  (as(time_spec_s_t, (tu) / __time_unit_factor(res)))

#define __time_unit_to_spec_tv_nsec(res, tu) \
  (as(time_spec_ns_t, ((tu) % __time_unit_factor(res)) * (time_unit_factor_ns / __time_unit_factor(res))))

#define __time_spec_tv_sec_to_unit(res, pts) \
  (as(__time_unit_type(res), (pts)->tv_sec) * as(__time_unit_type(res), __time_unit_factor(res)))

#define __time_spec_tv_nsec_to_unit(res, pts) \
  (as(__time_unit_type(res), (pts)->tv_nsec / (time_unit_factor_ns / __time_unit_factor(res))))

#define __time_spec_assign_name(res)  PASTE(time_spec_assign_,  res)
#define __time_spec_to_unit_name(res) PASTE(time_spec_to_unit_, res)
#define __time_unit_to_spec_name(res) PASTE(time_unit_to_spec_, res)

#undef  __expand_tu_res
#define __expand_tu_res(res) \
  static always_inline void \
  __time_spec_assign_name(res)(time_spec_t *pts, __time_unit_type(res) tu) \
  { \
    assert(pts != nullptr); \
    pts->tv_sec  = __time_unit_to_spec_tv_sec(res, tu); \
    pts->tv_nsec = __time_unit_to_spec_tv_nsec(res, tu); \
  } \
  \
  __nodiscard static always_inline __time_unit_type(res) \
  __time_spec_to_unit_name(res)(time_spec_t const *pts) \
  { \
    assert(pts != nullptr); \
    return __time_spec_tv_sec_to_unit(res, pts) \
         + __time_spec_tv_nsec_to_unit(res, pts); \
  } \
  \
  __nodiscard static always_inline time_spec_t \
  __time_unit_to_spec_name(res)(__time_unit_type(res) tu) \
  { \
    return make_v(time_spec_t, \
      .tv_sec  = __time_unit_to_spec_tv_sec(res, tu), \
      .tv_nsec = __time_unit_to_spec_tv_nsec(res, tu)); \
  }

__expand_tu_res_all()
#undef  __expand_tu_res

/* normalized `time_spec_t` comparison & arithmetic (`tv_nsec` in `[0, 10^9)`) */
__nodiscard static always_inline i32
time_spec_compare(time_spec_t const *lhs, time_spec_t const *rhs)
{
  assert(lhs != nullptr);
  assert(rhs != nullptr);

  if (lhs->tv_sec != rhs->tv_sec)
    return (lhs->tv_sec < rhs->tv_sec) ? -1 : 1;
  if (lhs->tv_nsec != rhs->tv_nsec)
    return (lhs->tv_nsec < rhs->tv_nsec) ? -1 : 1;
  return 0;
}

__nodiscard static always_inline bool
time_spec_equal(time_spec_t const *lhs, time_spec_t const *rhs)
{ return time_spec_compare(lhs, rhs) == 0; }

__nodiscard static always_inline time_spec_t
time_spec_add(time_spec_t const *lhs, time_spec_t const *rhs)
{
  assert(lhs != nullptr);
  assert(rhs != nullptr);
  assert(lhs->tv_nsec >= 0 && lhs->tv_nsec < time_unit_factor_ns);
  assert(rhs->tv_nsec >= 0 && rhs->tv_nsec < time_unit_factor_ns);

  time_spec_t res = {
    .tv_sec  = lhs->tv_sec  + rhs->tv_sec,
    .tv_nsec = lhs->tv_nsec + rhs->tv_nsec,
  };
  if (res.tv_nsec >= time_unit_factor_ns) {
    res.tv_sec  += 1;
    res.tv_nsec -= time_unit_factor_ns;
  }
  return res;
}

__nodiscard static always_inline time_spec_t
time_spec_sub(time_spec_t const *lhs, time_spec_t const *rhs)
{
  assert(lhs != nullptr);
  assert(rhs != nullptr);
  assert(lhs->tv_nsec >= 0 && lhs->tv_nsec < time_unit_factor_ns);
  assert(rhs->tv_nsec >= 0 && rhs->tv_nsec < time_unit_factor_ns);

  time_spec_t res = {
    .tv_sec  = lhs->tv_sec  - rhs->tv_sec,
    .tv_nsec = lhs->tv_nsec - rhs->tv_nsec,
  };
  if (res.tv_nsec < 0) {
    res.tv_sec  -= 1;
    res.tv_nsec += time_unit_factor_ns;
  }
  return res;
}

#include "../__implementation/config.h"
#if USE_VI_LIB_IMPLEMENTATION_EMBEDDED_TESTS
#include "../__implementation/embedded_test.h"

declare_implementation_embedded_test(time_spec_unit_conversions)
{
  time_spec_t ts;

  /* `s` */
  ts = time_unit_to_spec_s(3);
  expect_eq(ts.tv_sec,  3);
  expect_eq(ts.tv_nsec, 0);
  expect_eq(time_spec_to_unit_s(&ts), 3ull);

  /* `ms` */
  time_spec_assign_ms(&ts, 2750);
  expect_eq(ts.tv_sec,  2);
  expect_eq(ts.tv_nsec, 750000000);
  expect_eq(time_spec_to_unit_ms(&ts), 2750ull);

  /* `us` */
  time_spec_assign_us(&ts, 1234567);
  expect_eq(ts.tv_sec,  1);
  expect_eq(ts.tv_nsec, 234567000);
  expect_eq(time_spec_to_unit_us(&ts), 1234567ull);

  /* `ns` */
  time_spec_assign_ns(&ts, 5000000042ull);
  expect_eq(ts.tv_sec,  5);
  expect_eq(ts.tv_nsec, 42);
  expect_eq(time_spec_to_unit_ns(&ts), 5000000042ull);
}

declare_implementation_embedded_test(time_spec_arithmetic)
{
  time_spec_t a = time_unit_to_spec_ms(1750); /* 1s + 750ms */
  time_spec_t b = time_unit_to_spec_ms(500);  /* 0s + 500ms */

  /* `time_spec_compare` & `time_spec_equal` */
  expect_gt(time_spec_compare(&a, &b), 0);
  expect_lt(time_spec_compare(&b, &a), 0);
  expect_eq(time_spec_compare(&a, &a), 0);
  expect_true(time_spec_equal(&a, &a));
  expect_false(time_spec_equal(&a, &b));

  /* `time_spec_add` with nanosecond carry (`750ms + 500ms = 2s + 250ms`) */
  time_spec_t sum = time_spec_add(&a, &b);
  expect_eq(sum.tv_sec,  2);
  expect_eq(sum.tv_nsec, 250000000);

  /* `time_spec_sub` with nanosecond borrow (`2s + 250ms - 500ms = 1s + 750ms`) */
  time_spec_t diff = time_spec_sub(&sum, &b);
  expect_true(time_spec_equal(&diff, &a));
}

#endif // USE_VI_LIB_IMPLEMENTATION_EMBEDDED_TESTS
#endif // __VI_TIME__TYPES_H
