// Copyright (c) 2026 vacuum-infinitum
// SPDX-License-Identifier: MIT

#ifndef __VI_COMPILER__SOURCE_LOCATION_H
#define __VI_COMPILER__SOURCE_LOCATION_H

#include "attributes.h"
#include "types.h"
#include <sys/cdefs.h> /* __GNUC_PREREQ */

#define SRC_LOC_FILE_PATH __FILE__
#define SRC_LOC_FILE_LINE __LINE__

#if defined(__FILE_NAME__)
# define SRC_LOC_FILE_NAME __FILE_NAME__
#endif

/* Version 2.4 and later of GCC define `__PRETTY_FUNCTION__`
   which contains the name of the function currently being defined.
   This is broken in G++ before version 2.6. */
#if (defined(__cplusplus) ? __GNUC_PREREQ(2, 6) : __GNUC_PREREQ(2, 4))
# define SRC_LOC_FUNC_SIGN __extension__ __PRETTY_FUNCTION__
#endif

#define SRC_LOC_FUNC_NAME __func__

typedef struct src_loc_file_s {
  char const *path;
  char const *name;
  u32         line;
} src_loc_file_t;

#ifndef SRC_LOC_FILE_NAME
static __always_inline char const *
__file_path2name(char const *path)
{
  char const *name = nullptr;
#if __has_builtin(__builtin_strrchr)
  name = __builtin_strrchr(path, '/');
#else
  for (char const *p = path; *p; ++p)
    if (*p == '/') name = p;
#endif
  return name ? name + 1 : path;
}
#endif

static __always_inline char const *
src_loc_file_path_lazy(src_loc_file_t *slf)
{
  return slf->path;
}

static __always_inline char const *
src_loc_file_name_lazy(src_loc_file_t *slf)
{
#ifdef SRC_LOC_FILE_NAME
  return slf->name;
#else
  return slf->name ?: (slf->name = __file_path2name(slf->path));
#endif
}

static __always_inline u32
src_loc_file_line_lazy(src_loc_file_t *slf)
{
  return slf->line;
}

#ifdef SRC_LOC_FILE_NAME
# define src_loc_file_lazy()   \
  (src_loc_file_t) {           \
    .path = SRC_LOC_FILE_PATH, \
    .name = SRC_LOC_FILE_NAME, \
    .line = SRC_LOC_FILE_LINE, \
  }
#else
# define src_loc_file_lazy()   \
  (src_loc_file_t) {           \
    .path = SRC_LOC_FILE_PATH, \
    .line = SRC_LOC_FILE_LINE, \
  }
#endif

static __always_inline src_loc_file_t
__src_loc_file(
  char const *path,
#if defined(SRC_LOC_FILE_NAME)
  char const *name,
#endif
  u32         line
){
  return (src_loc_file_t) {
    .path = path,
#if defined(SRC_LOC_FILE_NAME)
    .name = name,
#else
    .name = __file_path2name(path),
#endif
    .line = line
  };
}

#ifdef SRC_LOC_FILE_NAME
# define src_loc_file() \
  __src_loc_file(SRC_LOC_FILE_PATH, SRC_LOC_FILE_NAME, SRC_LOC_FILE_LINE)
#else
# define src_loc_file() \
  __src_loc_file(SRC_LOC_FILE_PATH, SRC_LOC_FILE_LINE)
#endif


typedef struct src_loc_func_s {
  char const *sign;
  char const *name;
} src_loc_func_t;

static __always_inline char const *
src_loc_func_sign_lazy(src_loc_func_t *slf)
{
  return slf->sign;
}

static __always_inline char const *
src_loc_func_name_lazy(src_loc_func_t *slf)
{
  return slf->name;
}

#ifdef SRC_LOC_FUNC_SIGN
# define src_loc_func_lazy()   \
  (src_loc_func_t) {           \
    .sign = SRC_LOC_FUNC_SIGN, \
    .name = SRC_LOC_FUNC_NAME, \
  }
#else
# define src_loc_func_lazy()   \
  (src_loc_func_t) {           \
    .sign = SRC_LOC_FUNC_NAME, \
    .name = SRC_LOC_FUNC_NAME, \
  }
#endif

static __always_inline src_loc_func_t
__src_loc_func(
#if defined(SRC_LOC_FUNC_SIGN)
  char const *sign,
#endif
  char const *name
){
  return (src_loc_func_t) {
#if defined(SRC_LOC_FUNC_SIGN)
    .sign = sign,
#else
    .sign = name,
#endif
    .name = name,
  };
}

#ifdef SRC_LOC_FUNC_SIGN
# define src_loc_func() \
  __src_loc_func(SRC_LOC_FUNC_SIGN, SRC_LOC_FUNC_NAME)
#else
# define src_loc_func() \
  __src_loc_func(SRC_LOC_FUNC_NAME)
#endif


typedef struct src_loc_s {
  src_loc_file_t file;
  src_loc_func_t func;
} src_loc_t;

#define src_loc_lazy()           \
  (src_loc_t) {                  \
    .file = src_loc_file_lazy(), \
    .func = src_loc_func_lazy(), \
  }

static __always_inline src_loc_t
__src_loc(src_loc_file_t file, src_loc_func_t func)
{
  return (src_loc_t) {
    .file = file,
    .func = func
  };
}

#define src_loc() \
  __src_loc(src_loc_file(), src_loc_func())

#endif // __VI_COMPILER__SOURCE_LOCATION_H
