// Copyright (c) 2026 vacuum-infinitum
// SPDX-License-Identifier: MIT
//
// Single-allocation arena helper that carves one heap block into multiple
// typed, properly aligned sub-buffers in a single `mem_alloc()` / `mem_zalloc()` call.
//
// Example:
//  u64 *ids   = nullptr;
//  u8  *flags = nullptr;
//
//  void *arena = fixed_arena_alloc(
//    fixed_arena_group(u64, { &ids,   16 }),
//    fixed_arena_group(u8,  { &flags, 32 }));
//  if (!arena)
//    return -ENOMEM;
//
//  `ids`   is aligned to `align_of(u64)` with space for 16 elements
//  `flags` is aligned to `align_of(u8)`  with space for 32 elements
//
// Free the entire arena at once when done:
//  mem_free(arena);
//
// Notes:
//  - sections with `size == 0` receive `nullptr` without terminating traversal.
//  - returns `nullptr` on integer overflow, empty total size, or OOM.

#ifndef __VI_MEMORY__FIXED_ARENA_H
#define __VI_MEMORY__FIXED_ARENA_H

#include "../compiler.h"
#include "allocator.h"

struct __fixed_arena_section {
  void  * const pptr;
  usize   const size;
};

#define __fixed_arena_section_sentinel() \
  { nullptr, 0 }

#define fixed_arena_section(__pptr, __size) \
  { (__pptr), (__size) }

struct __fixed_arena_section_group {
  usize                        const         type_size;
  usize                        const         alignment;
  struct __fixed_arena_section const * const sections;
};

#define __fixed_arena_section_group_sentinel() \
  { 0, 0, nullptr }

#define fixed_arena_group_custom(__type_size, __alignment, __sections...) \
  {                                                                       \
    .type_size = (__type_size),                                           \
    .alignment = (__alignment),                                           \
    .sections  = (struct __fixed_arena_section const []) {                \
      __sections,                                                         \
      __fixed_arena_section_sentinel(),                                   \
    },                                                                    \
  }

#define fixed_arena_group(T, __sections...) \
  fixed_arena_group_custom(size_of(T), align_of(T), __sections)

__nodiscard void *
__fixed_arena_alloc(usize *out_size, bool zero,
                    struct __fixed_arena_section_group const * const groups);


#define fixed_arena_alloc_n(out_size, __groups...)    \
  __fixed_arena_alloc((out_size), false,              \
    (struct __fixed_arena_section_group const []) {   \
      __groups,                                       \
      __fixed_arena_section_group_sentinel(),         \
    })

#define fixed_arena_zalloc_n(out_size, __groups...)   \
  __fixed_arena_alloc((out_size), true,               \
    (struct __fixed_arena_section_group const []) {   \
      __groups,                                       \
      __fixed_arena_section_group_sentinel(),         \
    })

#define fixed_arena_alloc(__groups...) \
  fixed_arena_alloc_n(nullptr, __groups)

#define fixed_arena_zalloc(__groups...) \
  fixed_arena_zalloc_n(nullptr, __groups)

#include "../__implementation/config.h"
#if USE_VI_LIB_IMPLEMENTATION
#include <string.h>

void *
__fixed_arena_alloc(usize *out_size, bool zero,
                    struct __fixed_arena_section_group const * const groups)
{
  struct __fixed_arena_section_group const *g;
  struct __fixed_arena_section       const *s;
  u8                                       *data, *p;
  usize                                     size, g_size, s_size;
  bool                                      g_nonempty;

  size = 0;
  for (g = groups; g->sections != nullptr; ++g) {
    assert(g->type_size > 0);
    assert(has_single_bit(g->alignment));

    g_size     = 0;
    g_nonempty = false;
    for (s = g->sections; s->pptr != nullptr; ++s) {
      if (s->size == 0)
        continue;

      g_nonempty = true;
      if (__builtin_mul_overflow(g->type_size, s->size, &s_size)
       || __builtin_add_overflow(g_size, s_size, &g_size))
        return nullptr;
    }

    if (g_nonempty) {
      if (__builtin_add_overflow(g_size, g->alignment - 1, &g_size)
       || __builtin_add_overflow(size, g_size, &size))
        return nullptr;
    }
  }

  if (size == 0)
    return nullptr;

  /* Prefer `mem_zalloc()` (`calloc()`) over `mem_alloc()` + `mem_set()` when
     zeroing: for large allocations backed by anonymous `mmap()` pages, `calloc()`
     knows the kernel already provides demand-zeroed pages and skips eager
     `mem_set()`, avoiding upfront page faults and double-zeroing. */
  data = zero ? mem_zalloc(size) : mem_alloc(size);
  if (!data)
    return nullptr;

  if (out_size)
    *out_size = size;

  p = data;
  for (g = groups; g->sections != nullptr; ++g) {
    p = align_ptr(p, g->alignment);
    for (s = g->sections; s->pptr != nullptr; ++s) {
      void *s_ptr = (s->size > 0) ? as_opaque(p) : nullptr;
      mem_copy(s->pptr, &s_ptr, size_of(s_ptr));
      p += g->type_size * s->size;
    }
  }

  return data;
}

#if USE_VI_LIB_IMPLEMENTATION_EMBEDDED_TESTS
#include "../__implementation/embedded_test.h"

declare_implementation_embedded_test(fixed_arena)
{
  void *arena = nullptr;
  u8   *bytes = (u8  *)0x1;
  u64  *quads = (u64 *)0x1;
  u32  *empty = (u32 *)0x1;
  u8   *cache = (u8  *)0x1;
  usize total = 0;

  /* 1. all-zero-size sections return `nullptr` without allocating */
  arena = fixed_arena_alloc(
    fixed_arena_group(u64, { &quads, 0 }),
    fixed_arena_group(u8,  { &bytes, 0 }));
  expect_eq(arena, nullptr);

  /* 2. multi-group alignment (unaligned `u8` group before `u64` and 64-byte aligned group) */
  arena = fixed_arena_zalloc_n(&total,
    fixed_arena_group(u8,
      { &bytes, 3 }),
    fixed_arena_group(u64,
      { &quads, 4 },
      { &empty, 0 }),
    fixed_arena_group_custom(size_of(u8), 64,
      { &cache, 16 }));

  assert_ne(arena, nullptr);
  assert_ne(bytes, nullptr);
  assert_ne(quads, nullptr);
  expect_eq(empty, nullptr);
  assert_ne(cache, nullptr);
  expect_true(total >= 3 + 4 * size_of(u64) + 16);

  expect_true(is_aligned_ptr_to(u8,  bytes));
  expect_true(is_aligned_ptr_to(u64, quads));
  expect_true(is_aligned_ptr(cache, 64));

  /* verify `fixed_arena_zalloc_n` zeroed all active sections */
  for (usize i = 0; i < 3; ++i)
    expect_eq(bytes[i], 0u);
  for (usize i = 0; i < 4; ++i)
    expect_eq(quads[i], 0ull);
  for (usize i = 0; i < 16; ++i)
    expect_eq(cache[i], 0u);

  /* verify non-overlapping writes across sections */
  mem_set(bytes, 0xAA, 3);
  for (usize i = 0; i < 4; ++i)
    quads[i] = 0x1122334455667788ull;
  mem_set(cache, 0x55, 16);

  expect_eq(bytes[0], 0xAAu);
  expect_eq(bytes[2], 0xAAu);
  expect_eq(quads[0], 0x1122334455667788ull);
  expect_eq(quads[3], 0x1122334455667788ull);
  expect_eq(cache[0], 0x55u);
  expect_eq(cache[15], 0x55u);

  mem_free(arena);

  /* 3. overflow check (`type_size * size` exceeds `SIZE_MAX`) */
  arena = fixed_arena_alloc(
    fixed_arena_group(u64, { &quads, (SIZE_MAX / size_of(u64)) + 1 }));
  expect_eq(arena, nullptr);
}

#endif // USE_VI_LIB_IMPLEMENTATION_EMBEDDED_TESTS
#endif // USE_VI_LIB_IMPLEMENTATION
#endif // __VI_MEMORY__FIXED_ARENA_H
