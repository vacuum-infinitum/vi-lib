// Copyright (c) 2026 vacuum-infinitum
// SPDX-License-Identifier: MIT

#ifndef __VI_COMPILER__SOURCE_LOCATION_H
#define __VI_COMPILER__SOURCE_LOCATION_H

#include "attributes.h"
#include "types.h"

#define SRC_LOC_FILE_PATH   __FILE__
#define SRC_LOC_FILE_LINE   __LINE__

#if defined(__FILE_NAME__)
# define SRC_LOC_FILE_NAME  __FILE_NAME__
#endif

#define SRC_LOC_FUNC_SIGN   __extension__ __PRETTY_FUNCTION__
#define SRC_LOC_FUNC_NAME   __func__

struct src_loc_file {
  char const *path;
  char const *name;
  u32         line;
};

#ifndef SRC_LOC_FILE_NAME
static always_inline char const *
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

static always_inline char const *
src_loc_file_path_lazy(struct src_loc_file const *slf)
{ return slf->path; }

static always_inline char const *
src_loc_file_name_lazy(struct src_loc_file *slf)
{
#ifdef SRC_LOC_FILE_NAME
  return slf->name;
#else
  return slf->name ?: (slf->name = __file_path2name(slf->path));
#endif
}

static always_inline u32
src_loc_file_line_lazy(struct src_loc_file const *slf)
{ return slf->line; }

#ifdef SRC_LOC_FILE_NAME
# define src_loc_file_lazy()   \
  (struct src_loc_file) {      \
    .path = SRC_LOC_FILE_PATH, \
    .name = SRC_LOC_FILE_NAME, \
    .line = SRC_LOC_FILE_LINE, \
  }
#else
# define src_loc_file_lazy()   \
  (struct src_loc_file) {      \
    .path = SRC_LOC_FILE_PATH, \
    .line = SRC_LOC_FILE_LINE, \
  }
#endif

static always_inline struct src_loc_file
__src_loc_file(
  char const *path,
#if defined(SRC_LOC_FILE_NAME)
  char const *name,
#endif
  u32         line
){
  return (struct src_loc_file) {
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


struct src_loc_func {
  char const *sign;
  char const *name;
};

static always_inline char const *
src_loc_func_sign_lazy(struct src_loc_func const *slf)
{
  return slf->sign;
}

static always_inline char const *
src_loc_func_name_lazy(struct src_loc_func const *slf)
{
  return slf->name;
}

#define src_loc_func_lazy()    \
  (struct src_loc_func) {      \
    .sign = SRC_LOC_FUNC_SIGN, \
    .name = SRC_LOC_FUNC_NAME, \
  }

static always_inline struct src_loc_func
__src_loc_func(char const *sign, char const *name)
{
  return (struct src_loc_func) {
    .sign = sign,
    .name = name,
  };
}

#define src_loc_func() \
  __src_loc_func(SRC_LOC_FUNC_SIGN, SRC_LOC_FUNC_NAME)


struct src_loc {
  struct src_loc_file file;
  struct src_loc_func func;
};

#define src_loc_lazy()           \
  (struct src_loc) {             \
    .file = src_loc_file_lazy(), \
    .func = src_loc_func_lazy(), \
  }

static always_inline struct src_loc
__src_loc(struct src_loc_file file, struct src_loc_func func)
{
  return (struct src_loc) {
    .file = file,
    .func = func
  };
}

#define src_loc() \
  __src_loc(src_loc_file(), src_loc_func())

#endif // __VI_COMPILER__SOURCE_LOCATION_H
