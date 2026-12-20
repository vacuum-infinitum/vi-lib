// Copyright (c) 2026 vacuum-infinitum
// SPDX-License-Identifier: MIT
//
// Single-allocation arena helper that carves one heap block into multiple
// typed, properly aligned sub-buffers in a single `malloc()` call.
//
// Example:
//  u64 *ids   = nullptr;
//  u8  *flags = nullptr;
//
//  void *arena = fixed_arena_malloc(
//    fixed_arena_group(u64, { &ids,   16 }),
//    fixed_arena_group(u8,  { &flags, 32 }));
//  if (!arena)
//    return -ENOMEM;
//
//  `ids`   is aligned to `align_of(u64)` with space for 16 elements
//  `flags` is aligned to `align_of(u8)`  with space for 32 elements
//
// Free the entire arena at once when done:
//  free(arena);
//
// Notes:
//  - sections with `size == 0` receive `nullptr` without terminating traversal.
//  - returns `nullptr` on integer overflow, empty total size, or OOM.

#ifndef __VI_MEMORY__FIXED_ARENA_H
#define __VI_MEMORY__FIXED_ARENA_H

#include "../compiler.h"

struct __fixed_arena_section {
  void  * const pptr;
  usize   const size;
};

#define __fixed_arena_section_sentinel() \
  { nullptr, 0 }

struct __fixed_arena_section_group {
  usize                        const         type_size;
  usize                        const         alignment;
  struct __fixed_arena_section const * const sections;
};

#define __fixed_arena_section_group_sentinel() \
  { 0, 0, nullptr }

__nodiscard void *
__fixed_arena_malloc(struct __fixed_arena_section_group const * const groups);

#define fixed_arena_section(__pptr, __size) \
  { (__pptr), (__size) }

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

#define fixed_arena_malloc(__groups...)             \
  __fixed_arena_malloc(                             \
    (struct __fixed_arena_section_group const []) { \
      __groups,                                     \
      __fixed_arena_section_group_sentinel(),       \
    })

#include "../__implementation_config.h"
#if USE_VI_LIB_IMPLEMENTATION
#include <stdlib.h>
#include <string.h>

void *
__fixed_arena_malloc(struct __fixed_arena_section_group const * const groups)
{
  struct __fixed_arena_section_group const *g;
  struct __fixed_arena_section       const *s;
  u8                                       *data, *p;
  usize                                     size, g_size, s_size;

  size = 0;
  for (g = groups; g->sections != nullptr; ++g) {
    assert(g->type_size > 0);
    assert(has_single_bit(g->alignment));

    g_size = g->alignment - 1;
    for (s = g->sections; s->pptr != nullptr; ++s) {
      if (__builtin_mul_overflow(g->type_size, s->size, &s_size)
       || __builtin_add_overflow(g_size, s_size, &g_size))
        return nullptr;
    }

    if (__builtin_add_overflow(size, g_size, &size))
      return nullptr;
  }

  if (size == 0)
    return nullptr;

  data = malloc(size);
  if (!data)
    return nullptr;

  p = data;
  for (g = groups; g->sections != nullptr; ++g) {
    p = align_ptr(p, g->alignment);
    for (s = g->sections; s->pptr != nullptr; ++s) {
      void *s_ptr = (s->size > 0) ? (void *)(p) : nullptr;
      memcpy(s->pptr, &s_ptr, size_of(s_ptr));
      p += g->type_size * s->size;
    }
  }

  return data;
}

#endif // USE_VI_LIB_IMPLEMENTATION
#endif // __VI_MEMORY__FIXED_ARENA_H
