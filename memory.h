// Copyright (c) 2026 vacuum-infinitum
// SPDX-License-Identifier: MIT

#ifndef __VI_MEMORY_H
#define __VI_MEMORY_H

#include "compiler.h"
#include "memory/fixed_arena.h"

#include <stdlib.h>
#include <memory.h>

#define malloc_n_v(T, n)  as(T *, reallocarray(nullptr, as_usize(n), size_of(T)))
#define calloc_n_v(T, n)  as(T *, calloc(as_usize(n), size_of(T)))
#define malloc_v(T)       malloc_n_v(T, 1)
#define calloc_v(T)       calloc_n_v(T, 1)

#define _malloc_n_at(__ppx, ppx, n)         \
({                                          \
  __auto __ppx = (ppx);                     \
  assert(__ppx != nullptr);                 \
  *__ppx = malloc_n_v(type_of(**__ppx), n); \
})

#define _calloc_n_at(__ppx, ppx, n)         \
({                                          \
  __auto __ppx = (ppx);                     \
  assert(__ppx != nullptr);                 \
  *__ppx = calloc_n_v(type_of(**__ppx), n); \
})

#define malloc_n_at(ppx, n)  _malloc_n_at(UNISYM, ppx, n)
#define calloc_n_at(ppx, n)  _calloc_n_at(UNISYM, ppx, n)
#define malloc_at(ppx)       malloc_n_at(ppx, 1)
#define calloc_at(ppx)       calloc_n_at(ppx, 1)


#define _make_alloc_v(__px, T, init_list...) \
({                                           \
  __auto __px = malloc_v(T);                 \
  if (__px != nullptr)                       \
    make_at(__px, init_list);                \
  __px;                                      \
})

#define _make_alloc_at(__px, ppx, init_list...) \
({                                              \
  __auto __px = malloc_at(ppx);                 \
  if (__px != nullptr)                          \
    make_at(__px, init_list);                   \
  __px;                                         \
})

#define make_alloc_v(T, init_list...)    _make_alloc_v(UNISYM, T, init_list)
#define make_alloc_at(ppx, init_list...) _make_alloc_at(UNISYM, ppx, init_list)

#define _setfree(__ppx, ppx)           \
({                                     \
  __auto __ppx = (ppx);                \
  assert(__ppx != nullptr);            \
  (likely(*__ppx != nullptr))          \
    ? (free(*__ppx), *__ppx = nullptr) \
    : (*__ppx);                        \
})

#define setfree(px) \
  _setfree(UNISYM, &(px))

#define memzero(x)          memset((x), 0, size_of_data_at(x))
#define memzero_n(x, n)     memset((x), 0, size_of(0[x]) * as_usize(n))

#define mem_eq(m1, m2)      (0 == memcmp(m1, m2, size_of_data_at(m1)))
#define mem_eq_n(m1, m2, n) (0 == memcmp(m1, m2, size_of(0[m1]) * as_usize(n)))

__nodiscard void *
memdup(void const *src, usize size);

void
memswap(void *m1, void *m2, usize size);

__nodiscard i32
compute_growth_pow2(usize sizeof1, usize  old_cnt, usize  old_cap,
                    usize ext_cnt, usize *new_cnt, usize *new_cap);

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
