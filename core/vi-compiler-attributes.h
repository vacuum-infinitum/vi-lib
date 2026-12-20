#ifndef __VI_COMPILER_ATTRIBUTES_H
#define __VI_COMPILER_ATTRIBUTES_H

#define vi_aligned(x)        __attribute__((__aligned__(x)))
#define vi_aligned_largest   __attribute__((__aligned__))

#define vi_always_inline     inline __attribute__((__always_inline__))
#define vi_noinline          __attribute__((__noinline__))

#define vi_cleanup(func)     __attribute__((__cleanup__(func)))

#define vi_attr_const        __attribute__((__const__))

#define vi_pformat(a, b)     __attribute__((__format__(printf, a, b)))
#define vi_sformat(a, b)     __attribute__((__format__(scanf, a, b)))

#define vi_packed            __attribute__((__packed__))

#define vi_section(section)  __attribute__((__section__(section)))

#define vi_unused            __attribute__((__unused__))
#define vi_used              __attribute__((__used__))

#endif//__VI_COMPILER_ATTRIBUTES_H
