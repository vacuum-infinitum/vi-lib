// Copyright (c) 2026 vacuum-infinitum
// SPDX-License-Identifier: MIT

#ifndef __VI_COMPILER__ALIGN_H
#define __VI_COMPILER__ALIGN_H

#include "attributes.h"
#include "align_of.h"
#include "types.h"
#include "assert.h"
#include "bit.h"

__nodiscard static always_inline void *
align_ptr(void * const ptr, usize align)
{
  assert(has_single_bit(align));
  return as_opaque((as_uptr(ptr) + (align - 1)) & ~(align - 1));
}

__nodiscard static always_inline bool
is_aligned_ptr(void const * const ptr, usize align)
{
  assert(has_single_bit(align));
  return (as_uptr(ptr) & (align - 1)) == 0;
}

#define align_ptr_to(T, ptr)      align_ptr(ptr, align_of(T))
#define is_aligned_ptr_to(T, ptr) is_aligned_ptr(ptr, align_of(T))

#endif // __VI_COMPILER__ALIGN_H
