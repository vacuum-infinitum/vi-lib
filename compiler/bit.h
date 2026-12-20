// Copyright (c) 2026 vacuum-infinitum
// SPDX-License-Identifier: MIT

#ifndef __VI_COMPILER__BIT_H
#define __VI_COMPILER__BIT_H

#include "preprocessor.h"
#include "attributes.h"
#include "control_flow.h"
#include "type_of.h"
#include "size_of.h"


#if __has_builtin(__builtin_clzg)
# define __bit_clz(x) \
  ((int)(__builtin_clzg((x))))
#else
# define __bit_clz_promoted(x)          \
  ((int)(_Generic(0u + (x),             \
    unsigned int:       __builtin_clz,  \
    unsigned long:      __builtin_clzl, \
    unsigned long long: __builtin_clzll \
  )(0u + (x))))

# define __bit_clz(x) \
  (__bit_clz_promoted(x) - ((int)(bitsize_of(0u + (x)) - bitsize_of(x))))
#endif

#if __has_builtin(__builtin_ctzg)
# define __bit_ctz(x) \
  ((int)(__builtin_ctzg((x))))
#else
# define __bit_ctz(x)                   \
  ((int)(_Generic(0u + (x),             \
    unsigned int:       __builtin_ctz,  \
    unsigned long:      __builtin_ctzl, \
    unsigned long long: __builtin_ctzll \
  )(0u + (x))))
#endif

#if __has_builtin(__builtin_popcountg)
# define __bit_popcount(x) \
  ((int)(__builtin_popcountg((x))))
#else
# define __bit_popcount(x)                   \
  ((int)(_Generic(0u + (x),                  \
    unsigned int:       __builtin_popcount,  \
    unsigned long:      __builtin_popcountl, \
    unsigned long long: __builtin_popcountll \
  )(0u + (x))))
#endif

#define __bit_log2(x) \
  (((int)(bitsize_of(x))) - __bit_clz(x) - 1)

#if __has_builtin(__builtin_stdc_bit_width)
# define __bit_width(x) \
  ((int)(__builtin_stdc_bit_width(x)))
#else
# define __bit_width(x) \
  (__bit_log2(x) + 1)
#endif

#if __has_builtin(__builtin_stdc_bit_ceil)
# define __bit_ceil(x) \
  __builtin_stdc_bit_ceil(x)
#else
# define __bit_ceil(x) \
  ((type_of(x))(((type_of(x))(1)) << (((int)(bitsize_of(x))) - __bit_clz((type_of(x))((x) - 1)))))
#endif

#if __has_builtin(__builtin_stdc_bit_floor)
# define __bit_floor(x) \
  __builtin_stdc_bit_floor(x)
#else
# define __bit_floor(x) \
  ((type_of(x))(((type_of(x))(1)) << __bit_log2(x)))
#endif

__nodiscard static always_inline unsigned char
__bit_reverse_unsigned_char(unsigned char x)
{
#if __has_builtin(__builtin_bitreverse8) && (__CHAR_BIT__ == 8)
  return __builtin_bitreverse8(x);
#else
  x = (unsigned char)(((x >> 1) & 0x55u) | ((x & 0x55u) << 1));
  x = (unsigned char)(((x >> 2) & 0x33u) | ((x & 0x33u) << 2));
  x = (unsigned char)(((x >> 4) & 0x0Fu) | ((x & 0x0Fu) << 4));
  return x;
#endif
}

__nodiscard static always_inline unsigned short
__bit_reverse_unsigned_short(unsigned short x)
{
#if __has_builtin(__builtin_bitreverse16)
  return __builtin_bitreverse16(x);
#else
  x = (unsigned short)(((x >> 1) & 0x5555u) | ((x & 0x5555u) << 1));
  x = (unsigned short)(((x >> 2) & 0x3333u) | ((x & 0x3333u) << 2));
  x = (unsigned short)(((x >> 4) & 0x0F0Fu) | ((x & 0x0F0Fu) << 4));
  return __builtin_bswap16(x);
#endif
}

__nodiscard static always_inline unsigned int
__bit_reverse_unsigned_int(unsigned int x)
{
#if __has_builtin(__builtin_bitreverse32)
  return __builtin_bitreverse32(x);
#else
  x = ((x >> 1) & 0x55555555u) | ((x & 0x55555555u) << 1);
  x = ((x >> 2) & 0x33333333u) | ((x & 0x33333333u) << 2);
  x = ((x >> 4) & 0x0F0F0F0Fu) | ((x & 0x0F0F0F0Fu) << 4);
  return __builtin_bswap32(x);
#endif
}

__nodiscard static always_inline unsigned long
__bit_reverse_unsigned_long(unsigned long x)
{
#if __ULONG_MAX__ == __UINT32_MAX__
  return __bit_reverse_unsigned_int((unsigned int)(x));
#else
# if __has_builtin(__builtin_bitreverse64)
  return __builtin_bitreverse64(x);
# else
  x = ((x >> 1) & 0x5555555555555555ul) | ((x & 0x5555555555555555ul) << 1);
  x = ((x >> 2) & 0x3333333333333333ul) | ((x & 0x3333333333333333ul) << 2);
  x = ((x >> 4) & 0x0F0F0F0F0F0F0F0Ful) | ((x & 0x0F0F0F0F0F0F0F0Ful) << 4);
  return __builtin_bswap64(x);
# endif
#endif
}

__nodiscard static always_inline unsigned long long
__bit_reverse_unsigned_long_long(unsigned long long x)
{
#if __has_builtin(__builtin_bitreverse64)
  return __builtin_bitreverse64(x);
#else
  x = ((x >> 1) & 0x5555555555555555ull) | ((x & 0x5555555555555555ull) << 1);
  x = ((x >> 2) & 0x3333333333333333ull) | ((x & 0x3333333333333333ull) << 2);
  x = ((x >> 4) & 0x0F0F0F0F0F0F0F0Full) | ((x & 0x0F0F0F0F0F0F0F0Full) << 4);
  return __builtin_bswap64(x);
#endif
}


#define _has_single_bit(__x, x)           \
({                                        \
  __auto __x = (x);                       \
  (__x != 0) && ((__x & (__x - 1)) == 0); \
})

#define _bit_clz(__x, x)       \
({                             \
  __auto __x = (x);            \
  unlikely(__x == 0)           \
    ? ((int)(bitsize_of(__x))) \
    : __bit_clz(__x);          \
})

#define _bit_clo(__x, x)             \
({                                   \
  __auto __x = ((type_of(x))(~(x))); \
  unlikely(__x == 0)                 \
    ? ((int)(bitsize_of(__x)))       \
    : __bit_clz(__x);                \
})

#define _bit_ctz(__x, x)       \
({                             \
  __auto __x = (x);            \
  unlikely(__x == 0)           \
    ? ((int)(bitsize_of(__x))) \
    : __bit_ctz(__x);          \
})

#define _bit_cto(__x, x)             \
({                                   \
  __auto __x = ((type_of(x))(~(x))); \
  unlikely(__x == 0)                 \
    ? ((int)(bitsize_of(__x)))       \
    : __bit_ctz(__x);                \
})

#define _bit_popcount(__x, x) \
({                            \
  __auto __x = (x);           \
  __bit_popcount(__x);        \
})

#define _bit_log2(__x, x) \
({                        \
  __auto __x = (x);       \
  unlikely(__x == 0)      \
    ? 0                   \
    : __bit_log2(__x);    \
})

#define _bit_width(__x, x) \
({                         \
  __auto __x = (x);        \
  unlikely(__x == 0)       \
    ? 0                    \
    : __bit_width(__x);    \
})

#define _bit_ceil(__x, x) \
({                        \
  __auto __x = (x);       \
  unlikely(__x <= 1)      \
    ? ((type_of(__x))(1)) \
    : __bit_ceil(__x);    \
})

#define _bit_floor(__x, x) \
({                         \
  __auto __x = (x);        \
  unlikely(__x == 0)       \
    ? ((type_of(__x))(0))  \
    : __bit_floor(__x);    \
})

#define _bit_rotl(__x, __s, __w, __r, x, s)                  \
({                                                           \
  __auto    __x = (x);                                       \
  int       __s = ((int)(s));                                \
  int const __w = ((int)(bitsize_of(__x)));                  \
  int       __r = __s % __w;                                 \
  if (__r < 0)                                               \
    __r += __w;                                              \
  (__r == 0)                                                 \
    ? __x                                                    \
    : ((type_of(__x))((__x << __r) | (__x >> (__w - __r)))); \
})

#define _bit_rotr(__x, __s, __w, __r, x, s)                  \
({                                                           \
  __auto    __x = (x);                                       \
  int       __s = ((int)(s));                                \
  int const __w = ((int)(bitsize_of(__x)));                  \
  int       __r = __s % __w;                                 \
  if (__r < 0)                                               \
    __r += __w;                                              \
  (__r == 0)                                                 \
    ? __x                                                    \
    : ((type_of(__x))((__x >> __r) | (__x << (__w - __r)))); \
})

#define _bit_reverse(x)                               \
  _Generic((x),                                       \
    unsigned char:      __bit_reverse_unsigned_char,  \
    unsigned short:     __bit_reverse_unsigned_short, \
    unsigned int:       __bit_reverse_unsigned_int,   \
    unsigned long:      __bit_reverse_unsigned_long,  \
    unsigned long long: __bit_reverse_unsigned_long_long)(x)


#define has_single_bit(x) _has_single_bit (UNISYM, x)
#define bit_clz(x)        _bit_clz        (UNISYM, x)
#define bit_clo(x)        _bit_clo        (UNISYM, x)
#define bit_ctz(x)        _bit_ctz        (UNISYM, x)
#define bit_cto(x)        _bit_cto        (UNISYM, x)
#define bit_popcount(x)   _bit_popcount   (UNISYM, x)
#define bit_log2(x)       _bit_log2       (UNISYM, x)
#define bit_width(x)      _bit_width      (UNISYM, x)
#define bit_ceil(x)       _bit_ceil       (UNISYM, x)
#define bit_floor(x)      _bit_floor      (UNISYM, x)
#define bit_rotl(x, s)    _bit_rotl       (UNISYM, UNISYM, UNISYM, UNISYM, x, s)
#define bit_rotr(x, s)    _bit_rotr       (UNISYM, UNISYM, UNISYM, UNISYM, x, s)
#define bit_reverse(x)    _bit_reverse    (x)

#endif // __VI_COMPILER__BIT_H
