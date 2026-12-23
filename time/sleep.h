// Copyright (c) 2026 vacuum-infinitum
// SPDX-License-Identifier: MIT

#ifndef __VI_TIME__SLEEP_H
#define __VI_TIME__SLEEP_H

#include "types.h"

#if defined(_POSIX_C_SOURCE) && (_POSIX_C_SOURCE >= 200112L)
# define __VI_HAS_POSIX_CLOCK_NANOSLEEP 1
#else
# define __VI_HAS_POSIX_CLOCK_NANOSLEEP 0
#endif

#if !__VI_HAS_POSIX_CLOCK_NANOSLEEP \
 && !defined(__STDC_NO_THREADS__) && __has_include(<threads.h>)
# include <threads.h>
# define __VI_HAS_C11_THRD_SLEEP 1
#else
# define __VI_HAS_C11_THRD_SLEEP 0
#endif

#if __VI_HAS_POSIX_CLOCK_NANOSLEEP

#define __clock_sleep_name(res) PASTE(clock_sleep_, res)

i32
clock_sleep(clockid_t id, time_spec_t const *pts);

#undef  __expand_tu_res
#define __expand_tu_res(res) \
  i32 __clock_sleep_name(res)(clockid_t id, __time_unit_type(res) tu);

__expand_tu_res_all()
#undef  __expand_tu_res

#endif // __VI_HAS_POSIX_CLOCK_NANOSLEEP

#if __VI_HAS_POSIX_CLOCK_NANOSLEEP || __VI_HAS_C11_THRD_SLEEP

#define __time_sleep_name(res) PASTE(time_sleep_, res)

i32
time_sleep(time_spec_t const *pts);

#undef  __expand_tu_res
#define __expand_tu_res(res) \
  i32 __time_sleep_name(res)(__time_unit_type(res) tu);

__expand_tu_res_all()
#undef  __expand_tu_res

#endif // __VI_HAS_POSIX_CLOCK_NANOSLEEP || __VI_HAS_C11_THRD_SLEEP

#include "../__implementation/config.h"
#if USE_VI_LIB_IMPLEMENTATION
#include <errno.h>

#if __VI_HAS_POSIX_CLOCK_NANOSLEEP

i32
clock_sleep(clockid_t id, time_spec_t const *pts)
{
  time_spec_t req;
  i32         rc;

  assert(pts != nullptr);
  assert(pts->tv_sec >= 0);
  assert(pts->tv_nsec >= 0 && pts->tv_nsec < time_unit_factor_ns);

  req = *pts;
  rc  = clock_nanosleep(id, 0, &req, &req);
  if (rc != 0) {
    errno = rc;
    return -1;
  }
  return 0;
}

i32
clock_sleep_s(clockid_t id, time_unit_s_t tu)
{
  /* slice `tu` into chunks bounded by `type_max_v(time_spec_s_t)` so
     platforms with a signed 32-bit `time_t` (`INT32_MAX` ~ 68 years)
     never overflow `tv_sec` into a negative value. */
  umax const max_spec_s = type_max_v(time_spec_s_t);
  umax const max_unit_s = type_max_v(time_unit_s_t);

  time_spec_t ts = {0};

  do {
    if (max_unit_s > max_spec_s) {
      ts.tv_sec  = as(time_spec_s_t, min(tu, max_spec_s));
      tu        -= as(time_unit_s_t, ts.tv_sec);
    } else {
      ts.tv_sec  = as(time_spec_s_t, tu);
      tu         = 0;
    }

    if (clock_sleep(id, &ts) < 0)
      return -1;
  } while (tu > 0);

  return 0;
}

#undef  __expand_tu_res
#define __expand_tu_res(res) \
  i32 \
  __clock_sleep_name(res)(clockid_t id, __time_unit_type(res) tu) \
  { \
    time_spec_t ts = __time_unit_to_spec_name(res)(tu); \
    return clock_sleep(id, &ts); \
  }

__expand_tu_res_sub()
#undef  __expand_tu_res

i32
time_sleep(time_spec_t const *pts)
{ return clock_sleep(CLOCK_MONOTONIC, pts); }

#undef  __expand_tu_res
#define __expand_tu_res(res) \
  i32 \
  __time_sleep_name(res)(__time_unit_type(res) tu) \
  { return __clock_sleep_name(res)(CLOCK_MONOTONIC, tu); }

__expand_tu_res_all()
#undef  __expand_tu_res

#elif __VI_HAS_C11_THRD_SLEEP

i32
time_sleep(time_spec_t const *pts)
{
  assert(pts != nullptr);
  assert(pts->tv_sec >= 0);
  assert(pts->tv_nsec >= 0 && pts->tv_nsec < time_unit_factor_ns);

  return (thrd_sleep(pts, nullptr) == 0) ? 0 : -1;
}

i32
time_sleep_s(time_unit_s_t tu)
{
  umax const max_spec_s = type_max_v(time_spec_s_t);
  umax const max_unit_s = type_max_v(time_unit_s_t);

  time_spec_t ts = {0};

  do {
    if (max_unit_s > max_spec_s) {
      ts.tv_sec  = as(time_spec_s_t, min(tu, max_spec_s));
      tu        -= as(time_unit_s_t, ts.tv_sec);
    } else {
      ts.tv_sec  = as(time_spec_s_t, tu);
      tu         = 0;
    }

    if (time_sleep(&ts) < 0)
      return -1;
  } while (tu > 0);

  return 0;
}

#undef  __expand_tu_res
#define __expand_tu_res(res) \
  i32 \
  __time_sleep_name(res)(__time_unit_type(res) tu) \
  { \
    time_spec_t ts = __time_unit_to_spec_name(res)(tu); \
    return time_sleep(&ts); \
  }

__expand_tu_res_sub()
#undef  __expand_tu_res

#endif // __VI_HAS_POSIX_CLOCK_NANOSLEEP / __VI_HAS_C11_THRD_SLEEP

#if USE_VI_LIB_IMPLEMENTATION_EMBEDDED_TESTS && (__VI_HAS_POSIX_CLOCK_NANOSLEEP || __VI_HAS_C11_THRD_SLEEP)
#include "../__implementation/embedded_test.h"

declare_implementation_embedded_test(time_sleep)
{
  time_spec_t zero = {0};

  expect_eq(time_sleep(&zero), 0);
  expect_eq(time_sleep_s(0),   0);
  expect_eq(time_sleep_ms(0),  0);
  expect_eq(time_sleep_us(0),  0);
  expect_eq(time_sleep_ns(0),  0);
}

#endif // USE_VI_LIB_IMPLEMENTATION_EMBEDDED_TESTS
#endif // USE_VI_LIB_IMPLEMENTATION

#undef __VI_HAS_C11_THRD_SLEEP
#undef __VI_HAS_POSIX_CLOCK_NANOSLEEP

#endif // __VI_TIME__SLEEP_H
