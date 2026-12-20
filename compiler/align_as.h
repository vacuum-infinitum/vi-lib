// Copyright (c) 2026 vacuum-infinitum
// SPDX-License-Identifier: MIT

#ifndef __VI_COMPILER__ALIGN_AS_H
#define __VI_COMPILER__ALIGN_AS_H

#if (__STDC_VERSION__ < 202311L)
# define align_as(x) _Alignas(x)
#else
# define align_as(x) alignas(x)
#endif

#endif // __VI_COMPILER__ALIGN_AS_H
