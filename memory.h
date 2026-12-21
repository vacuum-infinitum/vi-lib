// Copyright (c) 2026 vacuum-infinitum
// SPDX-License-Identifier: MIT

#ifndef __VI_MEMORY_H
#define __VI_MEMORY_H

#include "compiler.h"
#include "memory/fixed_arena.h"
#include "memory/growth_policy.h"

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

#define _memzero_n(__x, __n, x, n)                       \
({                                                       \
  __auto __x = (x);                                      \
  usize  __n = as_usize(n);                              \
  (__n > 0) ? memset(__x, 0, size_of(*__x) * __n) : __x; \
})

#define _mem_eq_n(__m1, __m2, __n, m1, m2, n)                    \
({                                                               \
  __auto __m1 = (m1);                                            \
  __auto __m2 = (m2);                                            \
  usize  __n  = as_usize(n);                                     \
  (__n == 0) || (0 == memcmp(__m1, __m2, size_of(*__m1) * __n)); \
})

/* no multiple evaluation of `m1` or `m2 because object_size_at is const evaluated */
#define _mem_eq(m1, m2)                                   \
({                                                        \
  static_assert(object_size_at(m1) == object_size_at(m2), \
                "object size mismatch in mem_eq(); "      \
                "use mem_eq_n() instead");                \
  (0 == memcmp((m1), (m2), object_size_at(m1)));          \
})

#define memzero(x)          memset((x), 0, object_size_at(x))
#define memzero_n(x, n)     _memzero_n(UNISYM, UNISYM, x, n)

#define mem_eq(m1, m2)      _mem_eq(m1, m2)
#define mem_eq_n(m1, m2, n) _mem_eq_n(UNISYM, UNISYM, UNISYM, m1, m2, n)

__nodiscard void *
memdup(void const *src, usize size);

void
memswap(void *m1, void *m2, usize size);

#include "__implementation/config.h"
#if USE_VI_LIB_IMPLEMENTATION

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

#endif // USE_VI_LIB_IMPLEMENTATION
#endif // __VI_MEMORY_H
