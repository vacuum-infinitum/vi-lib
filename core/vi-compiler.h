#ifndef __VI_COMPILER_H
#define __VI_COMPILER_H

#include "vi-compiler-attributes.h"

#if defined(__GNUC__)

/*
 * calling noreturn functions, __builtin_unreachable() and __builtin_trap()
 * confuse the stack allocation in gcc, leading to overly large stack
 * frames, see https://gcc.gnu.org/bugzilla/show_bug.cgi?id=82365
 *
 * Adding an empty inline assembly before it works around the problem
 */
# undef  barrier_before_unreachable
# define barrier_before_unreachable() asm volatile("")

# undef unreachable
# define unreachable()            \
  do {                            \
    barrier_before_unreachable(); \
    __builtin_unreachable();      \
  } while(0)

#elif defined(__clang__)

/*
 * Clang prior to 17 is being silly and considers many __cleanup() variables
 * as unused (because they are, their sole purpose is to go out of scope).
 *
 * https://github.com/llvm/llvm-project/commit/877210faa447f4cc7db87812f8ed80e398fedd61
 */
# undef  __cleanup
# define __cleanup(func) __maybe_unused __attribute__((__cleanup__(func)))

#else
# error "unknown compiler"
#endif

#ifndef likely
#define likely(cond)   __builtin_expect(!!(cond), 1)
#endif
#ifndef unlikely
#define unlikely(cond) __builtin_expect(!!(cond), 0)
#endif

#ifndef unreachable
# define unreachable()       \
  do {                       \
    __builtin_unreachable(); \
  } while(0)
#endif

#ifndef __same_type
#define __same_type(a, b) __builtin_types_compatible_p(typeof(a), typeof(b))
#endif

#define VI_LIB_OPTIMIZE
#ifndef __compiletime_assert
# ifdef VI_LIB_OPTIMIZE
#  define __compiletime_assert(condition, msg, prefix, suffix)  \
  do {                                                          \
    extern void prefix ## suffix(void)                          \
      __noreturn __compiletime_error(msg);                      \
    if (!(condition))                                           \
      prefix ## suffix();                                       \
  } while(0)
# else
#  define __compiletime_assert(condition, msg, prefix, suffix) do {} while(0)
# endif
#endif

#ifndef _compiletime_assert
#define _compiletime_assert(condition, msg, prefix, suffix) \
  __compiletime_assert(condition, msg, prefix, suffix)
#endif

#ifndef compiletime_assert
#define compiletime_assert(condition, msg) \
  _compiletime_assert(condition, msg, __compiletime_assert_, __COUNTER__)
#endif

#ifndef __inline
#define __inline inline
#endif

#ifndef __extern_inline
#define __extern_inline         extern __inline        __gnu_inline
#endif

#ifndef __extern_always_inline
#define __extern_always_inline  extern __always_inline __gnu_inline
#endif

#endif//__VI_COMPILER_H
