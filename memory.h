// Copyright (c) 2026 vacuum-infinitum
// SPDX-License-Identifier: MIT

#ifndef __VI_MEMORY_H
#define __VI_MEMORY_H

#include "compiler.h"
#include "memory/fixed_arena.h"

#include <stdlib.h>
#include <memory.h>

__nodiscard void *
memdup(void const *src, usize size);

void
memswap(void *m1, void *m2, usize size);

__nodiscard i32
compute_growth_pow2(usize sizeof1, usize  old_cnt, usize  old_cap,
                    usize ext_cnt, usize *new_cnt, usize *new_cap);

#define malloc_v(T) \
  ((T *)(malloc(size_of(T))))

#define malloc_of(x) \
  malloc_v(type_of(x))

#define malloc_of_at(x) \
  malloc_v(type_of_at(x))

#define calloc_v(T, n) \
  ((T *)(calloc(n, size_of(T))))

#define calloc_of(x, n) \
  calloc_v(type_of(x), n)

#define calloc_of_at(x, n) \
  calloc_v(type_of_at(x), n)

#define memzero(x) \
  memset((x), 0, size_of_data_at(x))

#define memzero_n(x, n) \
  memset((x), 0, size_of_at(x) * (n))

#define mem_eq(m1, m2) \
  (memcmp(m1, m2, size_of_data_at(m1)) == 0)

#define mem_eq_n(m1, m2, n) \
  (memcmp(m1, m2, size_of_at(m1) * (n)) == 0)

#define __make_malloc_v(T, __x, init_list...) \
({                                            \
  T  *__x = malloc_v(T);                      \
  if (__x != nullptr)                         \
    *(__x) = make_v(T, init_list);            \
  __x;                                        \
})

#define make_malloc_v(T, init_list...) \
  __make_malloc_v(T, UNISYM, init_list)

#define make_malloc_of(x, init_list...) \
  make_malloc_v(type_of(x), init_list)

#define make_malloc_of_at(x, init_list...) \
  make_malloc_v(type_of_at(x), init_list)


/* wrapper for `free()`
   that checks `x` before the call, and sets it to `nullptr` after */
#define setfree(x)             \
  (likely(x != nullptr)        \
    ? (free(x), (x) = nullptr) \
    : (x))

#include "__implementation_config.h"
#if USE_VI_LIB_IMPLEMENTATION
#include <errno.h>

void *
memdup(void const *src, usize size)
{
  void *dst;

  if (!src || !size)
    return nullptr;

  dst = malloc(size);
  if (!dst)
    return nullptr;

  dst = memcpy(dst, src, size);
  return dst;
}

void
memswap(void *m1, void *m2, usize size)
{
  u8 *p = m1;
  u8 *q = m2;
  u8  tmp[64];

  if (unlikely(p == q || size == 0))
    return;

  while (size >= size_of(tmp)) {
    memcpy(tmp, p, size_of(tmp));
    memcpy(p,   q, size_of(tmp));
    memcpy(q, tmp, size_of(tmp));
    p    += size_of(tmp);
    q    += size_of(tmp);
    size -= size_of(tmp);
  }

  if (size > 0) {
    memcpy(tmp, p, size);
    memcpy(p,   q, size);
    memcpy(q, tmp, size);
  }
}

i32
compute_growth_pow2(usize sizeof1, usize  old_cnt, usize  old_cap,
                    usize ext_cnt, usize *new_cnt, usize *new_cap)
{
  usize max_cap = SIZE_MAX / sizeof1;
  usize tmp_cnt = old_cnt + ext_cnt;
  usize tmp_cap;

  if (tmp_cnt < old_cnt)
    /* new length overflows on calculation */
    return -EOVERFLOW;

  if (tmp_cnt > max_cap)
    /* new length overflows maximum capacity */
    return -EOVERFLOW;

  if (tmp_cnt <= old_cap) {
    *new_cnt = tmp_cnt;
    *new_cap = old_cap;
    /* new length fits current array capacity */
    return 0;
  }

  /* calculate new capacity as next power of 2 */
  tmp_cap = bit_ceil(tmp_cnt);

  if (tmp_cap > max_cap)
    /* new capacity overflows maximum capacity */
    return -EOVERFLOW;

  if (tmp_cap < old_cap)
    /* new capacity overflows on calculation,
       but fits into maximum capacity */
    tmp_cap = max_cap;

  *new_cnt = tmp_cnt;
  *new_cap = tmp_cap;
  return 1;
}

#endif // USE_VI_LIB_IMPLEMENTATION
#endif // __VI_MEMORY_H
