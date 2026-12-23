// Copyright (c) 2026 vacuum-infinitum
// SPDX-License-Identifier: MIT
//
// Clock timestamp queries (`clock_now`, `time_now_*`) and elapsed-duration
// helpers (`clock_elapsed`, `time_elapsed_*`).

#ifndef __VI_TIME__CLOCK_H
#define __VI_TIME__CLOCK_H

#include "types.h"

#if defined(_POSIX_C_SOURCE) && (_POSIX_C_SOURCE >= 199309L)
# define __VI_HAS_POSIX_CLOCK_GETTIME 1
#else
# define __VI_HAS_POSIX_CLOCK_GETTIME 0
#endif

#if !__VI_HAS_POSIX_CLOCK_GETTIME && defined(TIME_UTC)
# define __VI_HAS_C11_TIMESPEC_GET 1
#else
# define __VI_HAS_C11_TIMESPEC_GET 0
#endif

#if __VI_HAS_POSIX_CLOCK_GETTIME

__nodiscard i32
clock_now(clockid_t id, time_spec_t *out);

__nodiscard i32
clock_elapsed(clockid_t id, time_spec_t const *start, time_spec_t *out);

__nodiscard i32
time_now_monotonic(time_spec_t *out);

__nodiscard i32
time_elapsed_monotonic(time_spec_t const *start, time_spec_t *out);

#endif // __VI_HAS_POSIX_CLOCK_GETTIME

#if __VI_HAS_POSIX_CLOCK_GETTIME || __VI_HAS_C11_TIMESPEC_GET

__nodiscard i32
time_now_realtime(time_spec_t *out);

__nodiscard i32
time_elapsed_realtime(time_spec_t const *start, time_spec_t *out);

#endif // __VI_HAS_POSIX_CLOCK_GETTIME || __VI_HAS_C11_TIMESPEC_GET

#include "../__implementation/config.h"
#if USE_VI_LIB_IMPLEMENTATION

#if __VI_HAS_POSIX_CLOCK_GETTIME

i32
clock_now(clockid_t id, time_spec_t *out)
{
  assert(out != nullptr);
  return clock_gettime(id, out);
}

i32
clock_elapsed(clockid_t id, time_spec_t const *start, time_spec_t *out)
{
  time_spec_t now;
  i32         rc;

  assert(start != nullptr);
  assert(out   != nullptr);

  rc = clock_now(id, &now);
  if (unlikely(rc < 0))
    return rc;

  *out = time_spec_sub(&now, start);
  return 0;
}

i32
time_now_monotonic(time_spec_t *out)
{ return clock_now(CLOCK_MONOTONIC, out); }

i32
time_elapsed_monotonic(time_spec_t const *start, time_spec_t *out)
{ return clock_elapsed(CLOCK_MONOTONIC, start, out); }

i32
time_now_realtime(time_spec_t *out)
{ return clock_now(CLOCK_REALTIME, out); }

i32
time_elapsed_realtime(time_spec_t const *start, time_spec_t *out)
{ return clock_elapsed(CLOCK_REALTIME, start, out); }

#elif __VI_HAS_C11_TIMESPEC_GET

i32
time_now_realtime(time_spec_t *out)
{
  assert(out != nullptr);
  return (timespec_get(out, TIME_UTC) == TIME_UTC) ? 0 : -1;
}

i32
time_elapsed_realtime(time_spec_t const *start, time_spec_t *out)
{
  time_spec_t now;
  i32         rc;

  assert(start != nullptr);
  assert(out   != nullptr);

  rc = time_now_realtime(&now);
  if (unlikely(rc < 0))
    return rc;

  *out = time_spec_sub(&now, start);
  return 0;
}

#endif // __VI_HAS_POSIX_CLOCK_GETTIME / __VI_HAS_C11_TIMESPEC_GET

#if USE_VI_LIB_IMPLEMENTATION_EMBEDDED_TESTS && (__VI_HAS_POSIX_CLOCK_GETTIME || __VI_HAS_C11_TIMESPEC_GET)
#include "../__implementation/embedded_test.h"

declare_implementation_embedded_test(time_clock)
{
  time_spec_t t0 = {0}, t1 = {0}, dt = {0};

  expect_eq(time_now_realtime(&t0), 0);
  expect_eq(time_now_realtime(&t1), 0);
  expect_ge(time_spec_compare(&t1, &t0), 0);
  expect_eq(time_elapsed_realtime(&t0, &dt), 0);
  expect_ge(dt.tv_sec, 0);

#if __VI_HAS_POSIX_CLOCK_GETTIME
  expect_eq(time_now_monotonic(&t0), 0);
  expect_eq(time_now_monotonic(&t1), 0);
  expect_ge(time_spec_compare(&t1, &t0), 0);
  expect_eq(time_elapsed_monotonic(&t0, &dt), 0);
  expect_ge(dt.tv_sec, 0);
#endif
}

#endif // USE_VI_LIB_IMPLEMENTATION_EMBEDDED_TESTS
#endif // USE_VI_LIB_IMPLEMENTATION

#undef __VI_HAS_C11_TIMESPEC_GET
#undef __VI_HAS_POSIX_CLOCK_GETTIME

#endif // __VI_TIME__CLOCK_H
