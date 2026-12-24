// Copyright (c) 2026 vacuum-infinitum
// SPDX-License-Identifier: MIT

#ifndef __VI_COMPILER__ATTRIBUTES_H
#define __VI_COMPILER__ATTRIBUTES_H

/* keyword & statement replacements/extensions (no `__` prefix) */

#ifndef always_inline
#define always_inline                   inline __attribute__((__always_inline__))
#endif

#ifndef noinline
#define noinline                        __attribute__((__noinline__))
#endif

#ifndef gnu_inline
#define gnu_inline                      __attribute__((__gnu_inline__))
#endif

#ifndef extern_inline
#define extern_inline                   extern inline gnu_inline
#endif

#ifndef extern_always_inline
#define extern_always_inline            extern always_inline gnu_inline
#endif

#ifndef transparent_union
# if __has_attribute(__transparent_union__)
#  define transparent_union             union __attribute__((__transparent_union__))
# else
#  define transparent_union
# endif
#endif


/* function optimization hints & format attributes */

#ifndef __pure
#define __pure                          __attribute__((__pure__))
#endif

#ifndef __noreturn
# if (__STDC_VERSION__ >= 202311L)
#  define __noreturn                    [[noreturn]]
# else
#  define __noreturn                    __attribute__((__noreturn__))
# endif
#endif

#ifndef __nodiscard
# if (__STDC_VERSION__ >= 202311L)
#  define __nodiscard                   [[nodiscard]]
# elif __has_attribute(__warn_unused_result__)
#  define __nodiscard                   __attribute__((__warn_unused_result__))
# else
#  define __nodiscard
# endif
#endif

#ifndef __fallthrough
# if (__STDC_VERSION__ >= 202311L)
#  define __fallthrough                 [[fallthrough]]
# elif __has_attribute(__fallthrough__)
#  define __fallthrough                 __attribute__((__fallthrough__))
# else
#  define __fallthrough                 do {} while (0) /* fallthrough */
# endif
#endif

#ifndef __format_printf
#define __format_printf(a, b)           __attribute__((__format__(printf, a, b)))
#endif

#ifndef __format_scanf
#define __format_scanf(a, b)            __attribute__((__format__(scanf, a, b)))
#endif

#ifndef __artificial
# if __has_attribute(__artificial__)
#  define __artificial                  __attribute__((__artificial__))
# else
#  define __artificial
# endif
#endif

/* diagnostic & meta attributes (`__attr_` prefix) */

#ifndef __attr_const
#define __attr_const                    __attribute__((__const__))
#endif

#ifndef __attr_error
# if __has_attribute(__error__)
#  define __attr_error(msg)             __attribute__((__error__(msg)))
# else
#  define __attr_error(msg)
# endif
#endif

#ifndef __attr_warning
# if __has_attribute(__warning__)
#  define __attr_warning(msg)           __attribute__((__warning__(msg)))
# else
#  define __attr_warning(msg)
# endif
#endif

#ifndef __attr_copy
# if __has_attribute(__copy__)
#  define __attr_copy(arg)              __attribute__((__copy__(arg)))
# else
#  define __attr_copy(arg)
# endif
#endif


/* type, variable & memory layout */

#ifndef __packed
#define __packed                        __attribute__((__packed__))
#endif

#ifndef __aligned
#define __aligned(x)                    __attribute__((__aligned__(x)))
#endif

#ifndef __aligned_largest
#define __aligned_largest               __attribute__((__aligned__))
#endif

#ifndef __may_alias
#define __may_alias                     __attribute__((__may_alias__))
#endif

#ifndef __nonstring
# if __has_attribute(__nonstring__)
#  define __nonstring                   __attribute__((__nonstring__))
# else
#  define __nonstring
# endif
#endif


/* symbol visibility, sections, aliases & lifecycle */

#ifndef __used
#define __used                          __attribute__((__used__))
#endif

#ifndef __retain
# if __has_attribute(__retain__)
#  define __retain                      __attribute__((__retain__))
# else
#  define __retain
# endif
#endif

#ifndef __unused
# if (__STDC_VERSION__ >= 202311L)
#  define __unused                      [[maybe_unused]]
# else
#  define __unused                      __attribute__((__unused__))
# endif
#endif

#ifndef __section
#define __section(section)              __attribute__((__section__(section)))
#endif

#ifndef __alias
#define __alias(symbol)                 __attribute__((__alias__(symbol)))
#endif

#ifndef __weak
#define __weak                          __attribute__((__weak__))
#endif

#ifndef __weak_alias
#define __weak_alias(symbol)            __attribute__((__weak__, __alias__(symbol)))
#endif

#ifndef __cleanup
#define __cleanup(func)                 __attribute__((__cleanup__(func)))
#endif

#ifndef __constructor
#define __constructor(priority)         __attribute__((__constructor__(priority)))
#endif

#ifndef __destructor
#define __destructor(priority)          __attribute__((__destructor__(priority)))
#endif

#endif // __VI_COMPILER__ATTRIBUTES_H
