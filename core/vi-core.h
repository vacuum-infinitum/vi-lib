#ifndef __VI_CORE_H
#define __VI_CORE_H

#include "vi-types.h"
#include "vi-compiler.h"
#include "vi-member.h"
#include "vi-cstring.h"
#include "vi-string.h"

#include <stdlib.h>
#include <unistd.h>
#include <assert.h>
#include <string.h>

#include <stdio.h>
#include <errno.h>

static int
__always_inline __const __artificial
__vi_discard(int x, ...)
{
  return x;
}
#define vi_discard(...) __vi_discard(0, __VA_ARGS__)

#define vi_zero(x, s)     memset((x), 0, (s))

#define vi_ptr_zero(x)    vi_zero(x, sizeof(0[x]))
#define vi_ptr_free(x)    (likely(x) ? free((x), (x) = NULL) : (x))

#define vi_val_zero(x)    vi_ptr_zero(&(x))

#define vi_arr_size(x)    (sizeof(x) / sizeof(0[x]))
#define vi_arr_zero(x)    vi_zero(x, vi_arr_size(x))

#define vi_fd_invalid     -1
#define vi_fd_is_valid(x) ((x) > vi_fd_invalid)

#define vi_min(a, b)     \
({                       \
  typeof(a) __a = (a);   \
  typeof(b) __b = (b);   \
  __a < __b ? __a : __b; \
})

#define vi_max(a, b)     \
({                       \
  typeof(a) __a = (a);   \
  typeof(b) __b = (b);   \
  __a > __b ? __a : __b; \
})

#define vi_clamp(val, min, max)          \
({                                       \
  typeof(val) __val = (val);             \
  typeof(min) __min = (min);             \
  typeof(max) __max = (max);             \
  assert(__min <= __max);                \
  __val = __val < __min ? __min : __val; \
  __val > __max ? __max : __val;         \
})

#define VI_RANGE_TYPE_00 0b00
#define VI_RANGE_TYPE_01 0b01
#define VI_RANGE_TYPE_10 0b10
#define VI_RANGE_TYPE_11 0b11

#define vi_in_range(val, min, max, flg)                                \
({                                                                     \
  typeof(val) __val = (val);                                           \
  typeof(min) __min = (min);                                           \
  typeof(max) __max = (max);                                           \
  typeof(flg) __flg = (flg);                                           \
  (__min < __val || ((__flg & VI_RANGE_TYPE_10) && __val == __min)) && \
  (__val < __max || ((__flg & VI_RANGE_TYPE_01) && __val == __max));   \
})

#define vi_in_range_00(val, min, max) vi_in_range(val, min, max, VI_RANGE_TYPE_00)
#define vi_in_range_01(val, min, max) vi_in_range(val, min, max, VI_RANGE_TYPE_01)
#define vi_in_range_10(val, min, max) vi_in_range(val, min, max, VI_RANGE_TYPE_10)
#define vi_in_range_11(val, min, max) vi_in_range(val, min, max, VI_RANGE_TYPE_11)

#endif//__VI_CORE_H
