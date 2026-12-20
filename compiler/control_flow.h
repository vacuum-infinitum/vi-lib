// Copyright (c) 2026 vacuum-infinitum
// SPDX-License-Identifier: MIT

#ifndef __VI_COMPILER__CONTROL_FLOW_H
#define __VI_COMPILER__CONTROL_FLOW_H

#ifndef likely
# if __has_builtin(__builtin_expect)
#  define likely(cond) __builtin_expect(!!(cond), 1)
# else
#  define likely(cond) (cond)
# endif
#endif

#ifndef unlikely
# if __has_builtin(__builtin_expect)
#  define unlikely(cond) __builtin_expect(!!(cond), 0)
# else
#  define unlikely(cond) (cond)
# endif
#endif

#if (__STDC_VERSION__ >= 202311L)
# include <stddef.h> /* unreachable */
#endif

#ifndef unreachable
# if __has_builtin(__builtin_unreachable)
#  define unreachable() __builtin_unreachable()
# else
#  define unreachable() do {} while(0)
# endif
#endif

#endif // __VI_COMPILER__CONTROL_FLOW_H
