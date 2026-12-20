// Copyright (c) 2026 vacuum-infinitum
// SPDX-License-Identifier: MIT

#ifndef __VI_COMPILER__DISCARD_H
#define __VI_COMPILER__DISCARD_H

#include "attributes.h"

static __always_inline void
__discard(int x, ...)
{
  (void)(x);
}
#define discard(...) __discard(0, __VA_ARGS__)

#endif // __VI_COMPILER__DISCARD_H
