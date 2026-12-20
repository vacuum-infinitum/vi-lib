#ifndef __VI_COMPILER__DISCARD_H
#define __VI_COMPILER__DISCARD_H

#include "attributes.h"

static __always_inline __attr_const int
__discard(int x, ...)
{
  return x;
}
#define discard(...) __discard(0, __VA_ARGS__)

#endif // __VI_COMPILER__DISCARD_H
