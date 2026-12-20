#ifndef __VI_TYPES_H
#define __VI_TYPES_H

#include <stdint.h>
#include <stddef.h>
#include <stdarg.h>
#include <stdbool.h>

#include <linux/types.h>

#include <inttypes.h>

typedef __u8    u8;
typedef __u16   u16;
typedef __u32   u32;
typedef __u64   u64;

typedef __s8    s8;
typedef __s16   s16;
typedef __s32   s32;
typedef __s64   s64;

typedef float   f32;
typedef double  f64;

#define vi_null(type) ((type *)(0))

#endif//__VI_TYPES_H
