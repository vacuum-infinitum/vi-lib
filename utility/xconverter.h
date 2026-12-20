#ifndef __VI_LIB_UTILITY__XCONVERTER_H
#define __VI_LIB_UTILITY__XCONVERTER_H

#include "../compiler.h"
#include <ctype.h>

static inline u8
from_xdigit1(char const ch)
{
  if (isdigit(ch))            return ch - '0';
  if (ch >= 'A' && ch <= 'F') return ch - 'A' + 10;
  if (ch >= 'a' && ch <= 'f') return ch - 'a' + 10;
  unreachable();
}

static inline u8
from_xdigit2(char const chs[static const 2])
{
  return (from_xdigit1(chs[0]) << 4)
       | (from_xdigit1(chs[1]) << 0);
}

static inline void
to_xstring(size_t src_size, u8   const src[static const restrict src_size],
                            char       dst[static       restrict src_size * 2])
{
  static char const __0x[16] __nonstring = "0123456789abcdef";

  u8   const *s_it   = src;
  u8   const *s_it_e = src + src_size;
  char       *d_it   = dst;

  do {
    *d_it++ = __0x[(*s_it >> 4) & 0x0f];
    *d_it++ = __0x[(*s_it >> 0) & 0x0f];
  } while (++s_it < s_it_e);
}

static inline bool
from_xstring(size_t dst_size, u8         dst[static       restrict dst_size],
                              char const src[static const restrict dst_size * 2])
{
  u8         *d_it   = dst;
  char const *s_it   = src;
  char const *s_it_e = src + (dst_size * 2);
  char const *byte_b;

  do {
    byte_b = s_it;
    if (!isxdigit(*s_it++)
     || s_it == s_it_e
     || !isxdigit(*s_it++))
      return false;

    *d_it++ = from_xdigit2(byte_b);
  } while (s_it != s_it_e);

  return true;
}

#endif // __VI_LIB_UTILITY__XCONVERTER_H
