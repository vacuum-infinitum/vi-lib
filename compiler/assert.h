// Copyright (c) 2026 vacuum-infinitum
// SPDX-License-Identifier: MIT

#ifndef __VI_COMPILER__ASSERT_H
#define __VI_COMPILER__ASSERT_H

#include "preprocessor.h"
#include "attributes.h"
#include "discard.h"
#include "size_of.h"
#include <assert.h>

#ifdef __OPTIMIZE__
# define __compile_time_assert(condition, message, prefix, suffix) \
  do { \
    __noreturn extern void prefix##suffix(void) \
      __attr_error(message); \
    if (!(condition)) \
      prefix##suffix(); \
  } while(0)
#else
# define __compile_time_assert(condition, message, prefix, suffix) \
  ((void)(condition))
#endif

#define _compile_time_assert(condition, message, prefix, suffix) \
	__compile_time_assert(condition, message, prefix, suffix)

#define compile_time_assert(condition, message) \
  _compile_time_assert(condition, message, __compiletime_assert_, __COUNTER__)


#define constexpr_assert(condition, message) \
  ((int)(0 * sizeof(char[(condition) ? 1 : -1])))


#ifdef NDEBUG
# define assert_discard(expr) discard(expr)
#else
# define assert_discard(expr) assert(expr)
#endif

#endif // __VI_COMPILER__ASSERT_H
