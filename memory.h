#ifndef __VI_MEMORY_H
#define __VI_MEMORY_H

#include "compiler.h"

#include <stdlib.h>
#include <memory.h>

void *
memdup(void const *src, size_t size);

void
memswap(void *m1, void *m2, size_t size);

int
compute_growth_pow2(size_t sizeof1, size_t  old_cnt, size_t  old_cap,
                    size_t ext_cnt, size_t *new_cnt, size_t *new_cap);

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

#define __emplace_alloc_v(T, __x, init_list...) \
({                                              \
  T  *__x = malloc_v(T);                        \
  if (__x != nullptr)                           \
    *(__x) = emplace_v(T, init_list);           \
  __x;                                          \
})

#define emplace_alloc_v(T, init_list...) \
  __emplace_alloc_v(T, UNISYM, init_list)

#define emplace_alloc_of(x, init_list...) \
  emplace_alloc_v(type_of(x), init_list)

#define emplace_alloc_of_at(x, init_list...) \
  emplace_alloc_v(type_of_at(x), init_list)


/* wrapper for `free()`
   that checks `x` before the call, and sets it to `nullptr` after */
#define setfree(x)             \
  (likely(x != nullptr)        \
    ? (free(x), (x) = nullptr) \
    : (x))

#include "__implementation_config.h"
#if USE_VI_LIB_IMPLEMENTATION
#include <errno.h>

typedef struct { u8  c[1]; } mem_block_1;
typedef struct { u16 c[1]; } mem_block_2;
typedef struct { u32 c[1]; } mem_block_4;
typedef struct { u64 c[1]; } mem_block_8;
typedef struct { u64 c[2]; } mem_block_16;
typedef struct { u64 c[4]; } mem_block_32;
typedef struct { u64 c[8]; } mem_block_64;

void *
memdup(void const *src, size_t size)
{
  void *dst;

  if (!src)
    return nullptr;

  dst = malloc(size);
  if (!dst)
    return nullptr;

  dst = memcpy(dst, src, size);
  return dst;
}

void
memswap_bytewise(void *m1, void *m2, size_t size)
{
  u8 *p = m1;
  u8 *q = m2;
  u8 *e = p + size;
  u8  t;

  while (p < e) {
     t = *p;
    *p = *q;
    *q =  t;
    ++p;
    ++q;
  }
}

void
memswap_blockwise(void *m1, void *m2, size_t size, size_t block_size)
{
  u8 *p = m1;
  u8 *q = m2;
  u8 *e = p + size;
  u8  t[block_size];

  while (p + block_size <= e) {
    memcpy(t, p, block_size);
    memcpy(p, q, block_size);
    memcpy(q, t, block_size);
    p += block_size;
    q += block_size;
  }
  if (p < e)
    memswap_bytewise(p, q, e - p);
}

void
memswap(void *m1, void *m2, size_t size)
{
  #define __swap_block(type, p1, p2)                            \
  do {                                                          \
    type  *_x1 = (type *)(p1);                                  \
    type  *_x2 = (type *)(p2);                                  \
    size_t _xi = 0;                                             \
    for (; _xi < size_of(_x1->c) / size_of(0[_x1->c]); ++_xi) { \
      type_of(0[_x1->c]) tmp = _x1->c[_xi];                     \
      _x1->c[_xi]            = _x2->c[_xi];                     \
      _x2->c[_xi]            = tmp;                             \
    }                                                           \
  } while (0)

  switch (size) {
    case size_of(mem_block_1):  __swap_block(mem_block_1,  m1, m2); return;
    case size_of(mem_block_2):  __swap_block(mem_block_2,  m1, m2); return;
    case size_of(mem_block_4):  __swap_block(mem_block_4,  m1, m2); return;
    case size_of(mem_block_8):  __swap_block(mem_block_8,  m1, m2); return;
    case size_of(mem_block_16): __swap_block(mem_block_16, m1, m2); return;
    case size_of(mem_block_32): __swap_block(mem_block_32, m1, m2); return;
    case size_of(mem_block_64): __swap_block(mem_block_64, m1, m2); return;

    default: {
      memswap_blockwise(m1, m2, size, size_of(mem_block_64));
      return;
    }
  }
  #undef __swap_block
}

int
compute_growth_pow2(size_t sizeof1, size_t  old_cnt, size_t  old_cap,
                    size_t ext_cnt, size_t *new_cnt, size_t *new_cap)
{
  size_t max_cap = SIZE_MAX / sizeof1;
  size_t tmp_cnt = old_cnt + ext_cnt;
  size_t tmp_cap;

  if (tmp_cnt < old_cnt)
    /* new length overflows on calculation */
    return -EOVERFLOW;

  if (tmp_cnt > max_cap)
    /* new length overflows maximum capacity */
    return -EOVERFLOW;

  if (tmp_cnt < old_cap) {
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
