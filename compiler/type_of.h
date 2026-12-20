// Copyright (c) 2026 vacuum-infinitum
// SPDX-License-Identifier: MIT

#ifndef __VI_COMPILER__TYPE_OF_H
#define __VI_COMPILER__TYPE_OF_H

#if (__STDC_VERSION__ < 202311L)
# define type_of(x)        __typeof__(x)
# define __auto            __auto_type
#else
# define type_of(x)        typeof(x)
# define type_of_unqual(x) typeof_unqual(x)
# define __auto            auto
#endif

#define type_of_at(x)      type_of(0[x])

#endif // __VI_COMPILER__TYPE_OF_H
