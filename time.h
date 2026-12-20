// Copyright (c) 2026 vacuum-infinitum
// SPDX-License-Identifier: MIT

#ifndef __VI_TIME_H
#define __VI_TIME_H

#include "compiler.h"
#include <time.h>

/* tvs_*      - [t]ime [v]alue [s]tructure:
                `struct timeval` or `struct timespec` from <time.h>

   tvs_sec_t  - type for seconds      in `struct timeval` or `struct timespec`
   tvs_usec_t - type for microseconds in `struct timeval`
   tvs_nsec_t - type for nanoseconds  in `struct timespec`

   tvu_*      - [t]ime [v]alue [u]nit:
                time value with specific unit of time represented as an unsigned integer */

typedef type_of_member(struct timeval,  tv_sec)  tvs_sec_t;
typedef type_of_member(struct timeval,  tv_usec) tvs_usec_t;
typedef type_of_member(struct timespec, tv_nsec) tvs_nsec_t;

#define tvu_factor_s  1
#define tvu_factor_ms 1000
#define tvu_factor_us 1000000
#define tvu_factor_ns 1000000000

#define tvu2tvs_sec(tvu, factor) \
  ((tvs_sec_t)  (tvu / factor))

#define tvu2tvs_usec(tvu, factor) \
  ((tvs_usec_t) (tvu % factor) * (tvs_usec_t) (tvu_factor_us / factor))

#define tvu2tvs_nsec(tvu, factor) \
  ((tvs_nsec_t) (tvu % factor) * (tvs_nsec_t) (tvu_factor_ns / factor))

#define timespec_assign(pts, tvu, factor)     \
do {                                          \
  (pts)->tv_sec  = tvu2tvs_sec(tvu, factor);  \
  (pts)->tv_nsec = tvu2tvs_nsec(tvu, factor); \
} while (0)

#define timeval_assign(ptv, tvu, factor)      \
do {                                          \
  (ptv)->tv_sec  = tvu2tvs_sec(tvu, factor);  \
  (ptv)->tv_usec = tvu2tvs_usec(tvu, factor); \
} while (0)

#define timespec2tvu(pts, type, factor) \
  ((type)((pts)->tv_sec) * factor + (type)((pts)->tv_nsec / (tvu_factor_ns / factor)))

#define timeval2tvu(pts, type, factor) \
  ((type)((pts)->tv_sec) * factor + (type)((pts)->tv_usec / (tvu_factor_us / factor)))

i32
clock_nsleep(clockid_t id, u64 tvu_ns);

i32
clock_usleep(clockid_t id, u32 tvu_us);

i32
clock_msleep(clockid_t id, u32 tvu_ms);

i32
clock_ssleep(clockid_t id, u32 tvu_s);

__extern_inline i32
nsleep(u64 tvu_ns);

__extern_inline i32
usleep(u32 tvu_us);

__extern_inline i32
msleep(u32 tvu_ms);

__extern_inline i32
ssleep(u32 tvu_s);

#include "__implementation_config.h"
#if USE_VI_LIB_IMPLEMENTATION
#include <unistd.h>
#include <errno.h>

#define __clock_sleep(id, tvu, factor)     \
  ({                                       \
    i32             rc;                    \
    struct timespec ts;                    \
    timespec_assign(&ts, tvu, factor);     \
    rc = clock_nanosleep(id, 0, &ts, &ts); \
    if (rc != 0) {                         \
      errno = rc;                          \
      rc    = -1;                          \
    }                                      \
    rc;                                    \
  })

i32
clock_nsleep(clockid_t id, u64 tvu_ns)
{
  return __clock_sleep(id, tvu_ns, tvu_factor_ns);
}

i32
clock_usleep(clockid_t id, u32 tvu_us)
{
  return __clock_sleep(id, tvu_us, tvu_factor_us);
}

i32
clock_msleep(clockid_t id, u32 tvu_ms)
{
  return __clock_sleep(id, tvu_ms, tvu_factor_ms);
}

i32
clock_ssleep(clockid_t id, u32 tvu_s)
{
  /* special case as 'tvu_s' can overflow 'tvs_sec' on direct assignment */

  umax const max_tvs_sec = type_max_v(tvs_sec_t);
  umax const max_tvu_s   = type_max_v(type_of(tvu_s));

  i32             rc;
  struct timespec ts;

  do {
    if (max_tvu_s > max_tvs_sec) {
      ts.tv_sec += (type_of(ts.tv_sec))(min(tvu_s, max_tvs_sec));
      tvu_s     -= (type_of(tvu_s))    (ts.tv_sec);
    } else {
      ts.tv_sec = tvu_s;
      tvu_s = 0;
    }

    rc = clock_nanosleep(id, 0, &ts, &ts);
    if (rc != 0) {
      errno = rc;
      return -1;
    }
  } while (tvu_s > 0);

  return 0;
}

i32
nsleep(u64 tvu_ns)
{
  return clock_nsleep(CLOCK_REALTIME, tvu_ns);
}

i32
usleep(u32 tvu_us)
{
  return clock_usleep(CLOCK_REALTIME, tvu_us);
}

i32
msleep(u32 tvu_ms)
{
  return clock_msleep(CLOCK_REALTIME, tvu_ms);
}

i32
ssleep(u32 tvu_s)
{
  return clock_ssleep(CLOCK_REALTIME, tvu_s);
}

#undef __clock_sleep

#endif // USE_VI_LIB_IMPLEMENTATION
#endif // __VI_TIME_H
