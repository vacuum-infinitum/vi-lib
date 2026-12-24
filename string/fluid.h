// Copyright (c) 2026 vacuum-infinitum
// SPDX-License-Identifier: MIT

#ifndef __VI_STRING__FLUID_H
#define __VI_STRING__FLUID_H

#include "../compiler.h"
#include "../memory/allocator.h"
#include "../memory/operations.h"
#include "../containers/array/fluid.h"
#include "operations.h"
#include "range_operations.h"
#include "view.h"

#include <stdarg.h>
#include <stdio.h>

#if 1  /*==> [type] */

typedef struct_fluid_arr(fluid_str, char) fluid_str_t;

#endif /*<== [type] */
#if 1  /*==> [private] */
#if 1  /*==> ==> [fluid_arr accessor wrappers] */

#define __fluid_str_npos              __fluid_arr_npos
#define __fluid_str_data(fs)          __fluid_arr_data(fs)
#define __fluid_str_size(fs)          __fluid_arr_size(fs)
#define __fluid_str_capacity_raw(fs)  __fluid_arr_capacity(fs)
#define __fluid_str_capacity(fs)      (__fluid_str_capacity_raw(fs) ? (__fluid_str_capacity_raw(fs) - 1) : 0)
#define __fluid_str_elt_at(fs, i)     __fluid_arr_elt_at(fs, i)

#define __fluid_str_it_at(fs, i)      __fluid_arr_it_at(fs, i)
#define __fluid_str_it_begin(fs)      __fluid_arr_it_begin(fs)
#define __fluid_str_it_end(fs)        __fluid_arr_it_end(fs)
#define __fluid_str_it_penult(fs)     __fluid_arr_it_penult(fs)
#define __fluid_str_it_index(fs, it)  __fluid_arr_it_index(fs, it)

#endif /*<== <== [fluid_arr accessor wrappers] */
#if 1  /*==> ==> [helpers] */

static always_inline void
__fluid_str_write_nul(fluid_str_t *fs)
{
  assert(fs != nullptr);

  char        *data = __fluid_str_data(fs);
  usize const  size = __fluid_str_size(fs);

  if (unlikely(data == nullptr))
    return;

  assert(size < __fluid_str_capacity_raw(fs));
  data[size] = '\0';
}

#endif /*<== <== [helpers] */
#endif /*<== [private] */
#if 1  /*==> [public-api] */
#if 1  /*==> ==> [accessors, views & formatting] */

#define fluid_str_npos __fluid_str_npos

__nodiscard static always_inline char const *
__fluid_str_data_const(fluid_str_t const *fs)
{
  assert(fs != nullptr);
  return __fluid_str_data(fs);
}

__nodiscard static always_inline usize
fluid_str_size(fluid_str_t const *fs)
{
  assert(fs != nullptr);
  return __fluid_str_size(fs);
}

__nodiscard static always_inline usize
fluid_str_length(fluid_str_t const *fs)
{ return fluid_str_size(fs); }

__nodiscard static always_inline usize
fluid_str_capacity(fluid_str_t const *fs)
{
  assert(fs != nullptr);
  return __fluid_str_capacity(fs);
}

__nodiscard static always_inline bool
fluid_str_empty(fluid_str_t const *fs)
{
  assert(fs != nullptr);
  return __fluid_str_size(fs) == 0;
}

__nodiscard static always_inline char
fluid_str_at(fluid_str_t const *fs, usize i)
{
  assert(fs != nullptr);
  assert(i < __fluid_str_size(fs));
  return __fluid_str_elt_at(fs, i);
}

__nodiscard static always_inline char
fluid_str_first(fluid_str_t const *fs)
{ return fluid_str_at(fs, 0); }

__nodiscard static always_inline char
fluid_str_last(fluid_str_t const *fs)
{
  assert(fs != nullptr);
  assert(__fluid_str_size(fs) > 0);
  return __fluid_str_elt_at(fs, __fluid_str_size(fs) - 1);
}

__nodiscard static always_inline char const *
__fluid_str_it_at_const(fluid_str_t const *fs, usize i)
{
  assert(fs != nullptr);
  assert(i <= __fluid_str_size(fs));
  return __fluid_str_it_at(fs, i);
}

__nodiscard static always_inline char const *
__fluid_str_it_end_const(fluid_str_t const *fs)
{
  assert(fs != nullptr);
  return __fluid_str_it_end(fs);
}

__nodiscard static always_inline char const *
__fluid_str_it_penult_const(fluid_str_t const *fs)
{
  assert(fs != nullptr);
  assert(__fluid_str_size(fs) > 0);
  return __fluid_str_it_penult(fs);
}

__nodiscard static always_inline usize
fluid_str_it_index(fluid_str_t const *fs, char const *it)
{
  assert(fs != nullptr);
  assert(it >= __fluid_str_it_begin(fs));
  return (it < __fluid_str_it_end(fs))
    ? __fluid_str_it_index(fs, it)
    : fluid_str_npos;
}

#define fluid_str_data(fs)      invoke_preserve_pointer_cv(__fluid_str_data_const, fs)
#define fluid_str_it_at(fs, i)  invoke_preserve_pointer_cv(__fluid_str_it_at_const, fs, i)
#define fluid_str_it_begin(fs)  fluid_str_it_at(fs, 0)
#define fluid_str_it_end(fs)    invoke_preserve_pointer_cv(__fluid_str_it_end_const, fs)
#define fluid_str_it_penult(fs) invoke_preserve_pointer_cv(__fluid_str_it_penult_const, fs)


#define make_fluid_str_view(fs) \
  make_str_view_n(__fluid_str_data(fs), \
                  __fluid_str_size(fs))

__nodiscard static always_inline str_view_t
fluid_str_view(fluid_str_t const *fs)
{
  assert(fs != nullptr);
  return make_fluid_str_view(fs);
}


#define _fluid_str_pr_arg(__fs, fs)            \
({                                             \
  auto_type __fs = (fs);                       \
  assert(fluid_str_size(__fs) <= __INT_MAX__); \
  as_i32(fluid_str_size(__fs));                \
}), fluid_str_data(fs)

#define fluid_str_pr_fmt "%.*s"
#define fluid_str_pr_arg(fs) _fluid_str_pr_arg(UNISYM, fs)

#endif /*<== <== [accessors, views & formatting] */
#if 1  /*==> ==> [lifecycle, capacity & assignment] */

__nodiscard i32
fluid_str_ctor_n(fluid_str_t *fs, char const *s, usize len);

__nodiscard static always_inline i32
fluid_str_ctor_range(fluid_str_t *fs, char const *b, char const *e)
{
  assert(b <= e);
  return fluid_str_ctor_n(fs, b, as_usize(it_distance(b, e)));
}

__nodiscard static always_inline i32
fluid_str_ctor_view(fluid_str_t *fs, str_view_t const *sv)
{
  assert(sv != nullptr);
  return fluid_str_ctor_n(fs, str_view_data(sv), str_view_size(sv));
}

__nodiscard static always_inline i32
fluid_str_ctor_other(fluid_str_t *fs, fluid_str_t const *other)
{
  assert(other != nullptr);
  return fluid_str_ctor_n(fs, __fluid_str_data(other), __fluid_str_size(other));
}

__nodiscard i32
fluid_str_ctor_fill(fluid_str_t *fs, char ch, usize count);

i32
fluid_str_ctor_vformat(fluid_str_t * restrict fs, char const * restrict fmt, va_list ap)
  __format_printf(2, 0);

i32
fluid_str_ctor_format(fluid_str_t * restrict fs, char const * restrict fmt, ...)
  __format_printf(2, 3);

__nodiscard static always_inline fluid_str_t
fluid_str_from_n(char const *s, usize len)
{
  fluid_str_t fs = {0};
  i32         rc = fluid_str_ctor_n(&fs, s, len);
  assert_discard(rc == 0);
  return fs;
}

__nodiscard static always_inline fluid_str_t
fluid_str_from_range(char const *b, char const *e)
{
  fluid_str_t fs = {0};
  i32         rc = fluid_str_ctor_range(&fs, b, e);
  assert_discard(rc == 0);
  return fs;
}

__nodiscard static always_inline fluid_str_t
fluid_str_from_view(str_view_t const *sv)
{
  fluid_str_t fs = {0};
  i32         rc = fluid_str_ctor_view(&fs, sv);
  assert_discard(rc == 0);
  return fs;
}

__nodiscard static always_inline fluid_str_t
fluid_str_from_other(fluid_str_t const *other)
{
  fluid_str_t fs = {0};
  i32         rc = fluid_str_ctor_other(&fs, other);
  assert_discard(rc == 0);
  return fs;
}

__nodiscard static always_inline fluid_str_t
fluid_str_from_fill(char ch, usize count)
{
  fluid_str_t fs = {0};
  i32         rc = fluid_str_ctor_fill(&fs, ch, count);
  assert_discard(rc == 0);
  return fs;
}

fluid_str_t
fluid_str_from_vformat(char const * restrict fmt, va_list ap)
  __format_printf(1, 0);

fluid_str_t
fluid_str_from_format(char const * restrict fmt, ...)
  __format_printf(1, 2);

static always_inline void
fluid_str_dtor(fluid_str_t *fs)
{
  assert(fs != nullptr);
  fluid_arr_dtor(fs);
}

static always_inline void
fluid_str_clear(fluid_str_t *fs)
{
  assert(fs != nullptr);
  fluid_arr_clear(fs);
  __fluid_str_write_nul(fs);
}

__nodiscard i32
fluid_str_reserve(fluid_str_t *fs, usize min_capacity);

__nodiscard i32
fluid_str_shrink_to_fit(fluid_str_t *fs);

__nodiscard i32
fluid_str_assign_n(fluid_str_t *fs, char const *s, usize len);

__nodiscard static always_inline i32
fluid_str_assign_range(fluid_str_t *fs, char const *b, char const *e)
{
  assert(b <= e);
  return fluid_str_assign_n(fs, b, as_usize(it_distance(b, e)));
}

__nodiscard static always_inline i32
fluid_str_assign_view(fluid_str_t *fs, str_view_t const *sv)
{
  assert(sv != nullptr);
  return fluid_str_assign_n(fs, str_view_data(sv), str_view_size(sv));
}

__nodiscard static always_inline i32
fluid_str_assign_other(fluid_str_t *fs, fluid_str_t const *other)
{
  assert(other != nullptr);
  return fluid_str_assign_n(fs, __fluid_str_data(other), __fluid_str_size(other));
}

#define fluid_str_ctor(fs, s)   fluid_str_ctor_n   ((fs), (s), generic_str_length(s))
#define fluid_str_from(s)       fluid_str_from_n   (      (s), generic_str_length(s))
#define fluid_str_assign(fs, s) fluid_str_assign_n ((fs), (s), generic_str_length(s))

#endif /*<== <== [lifecycle, capacity & assignment] */
#if 1  /*==> ==> [comparison, prefix/suffix, search] */

__nodiscard static always_inline i32
fluid_str_compare_view(fluid_str_t const *fs, str_view_t const *sv)
{
  assert(fs != nullptr);
  assert(sv != nullptr);
  return str_view_compare_other(&make_fluid_str_view(fs), sv);
}

__nodiscard static always_inline i32
fluid_str_compare_other(fluid_str_t const *fs, fluid_str_t const *other)
{
  assert(other != nullptr);
  return fluid_str_compare_view(fs, &make_fluid_str_view(other));
}

__nodiscard static always_inline bool
fluid_str_equal_view(fluid_str_t const *fs, str_view_t const *sv)
{
  assert(fs != nullptr);
  assert(sv != nullptr);
  return str_view_equal_other(&make_fluid_str_view(fs), sv);
}

__nodiscard static always_inline bool
fluid_str_equal_other(fluid_str_t const *fs, fluid_str_t const *other)
{
  assert(other != nullptr);
  return fluid_str_equal_view(fs, &make_fluid_str_view(other));
}

__nodiscard static always_inline bool
fluid_str_has_prefix_view(fluid_str_t const *fs, str_view_t const *sv)
{
  assert(fs != nullptr);
  assert(sv != nullptr);
  return str_view_has_prefix_other(&make_fluid_str_view(fs), sv);
}

__nodiscard static always_inline bool
fluid_str_has_prefix_other(fluid_str_t const *fs, fluid_str_t const *other)
{
  assert(other != nullptr);
  return fluid_str_has_prefix_view(fs, &make_fluid_str_view(other));
}

__nodiscard static always_inline bool
fluid_str_has_prefix_char(fluid_str_t const *fs, char ch)
{
  assert(fs != nullptr);
  return str_view_has_prefix_char(&make_fluid_str_view(fs), ch);
}

__nodiscard static always_inline bool
fluid_str_has_suffix_view(fluid_str_t const *fs, str_view_t const *sv)
{
  assert(fs != nullptr);
  assert(sv != nullptr);
  return str_view_has_suffix_other(&make_fluid_str_view(fs), sv);
}

__nodiscard static always_inline bool
fluid_str_has_suffix_other(fluid_str_t const *fs, fluid_str_t const *other)
{
  assert(other != nullptr);
  return fluid_str_has_suffix_view(fs, &make_fluid_str_view(other));
}

__nodiscard static always_inline bool
fluid_str_has_suffix_char(fluid_str_t const *fs, char ch)
{
  assert(fs != nullptr);
  return str_view_has_suffix_char(&make_fluid_str_view(fs), ch);
}

__nodiscard static always_inline usize
fluid_str_find_at(fluid_str_t const *fs, char ch, usize pos)
{
  assert(fs != nullptr);
  return str_view_find_at(&make_fluid_str_view(fs), ch, pos);
}

__nodiscard static always_inline usize
fluid_str_find(fluid_str_t const *fs, char ch)
{ return fluid_str_find_at(fs, ch, 0); }

__nodiscard static always_inline usize
fluid_str_rfind_at(fluid_str_t const *fs, char ch, usize pos)
{
  assert(fs != nullptr);
  return str_view_rfind_at(&make_fluid_str_view(fs), ch, pos);
}

__nodiscard static always_inline usize
fluid_str_rfind(fluid_str_t const *fs, char ch)
{ return fluid_str_rfind_at(fs, ch, fluid_str_npos); }

__nodiscard static always_inline usize
fluid_str_find_sub_view_at(fluid_str_t const *fs, str_view_t const *sv, usize pos)
{
  assert(fs != nullptr);
  assert(sv != nullptr);
  return str_view_find_sub_other_at(&make_fluid_str_view(fs), sv, pos);
}

__nodiscard static always_inline usize
fluid_str_find_sub_other_at(fluid_str_t const *fs, fluid_str_t const *other, usize pos)
{
  assert(other != nullptr);
  return fluid_str_find_sub_view_at(fs, &make_fluid_str_view(other), pos);
}

__nodiscard static always_inline usize
fluid_str_find_sub_view(fluid_str_t const *fs, str_view_t const *sv)
{ return fluid_str_find_sub_view_at(fs, sv, 0); }

__nodiscard static always_inline usize
fluid_str_find_sub_other(fluid_str_t const *fs, fluid_str_t const *other)
{ return fluid_str_find_sub_other_at(fs, other, 0); }

__nodiscard static always_inline usize
fluid_str_rfind_sub_view_at(fluid_str_t const *fs, str_view_t const *sv, usize pos)
{
  assert(fs != nullptr);
  assert(sv != nullptr);
  return str_view_rfind_sub_other_at(&make_fluid_str_view(fs), sv, pos);
}

__nodiscard static always_inline usize
fluid_str_rfind_sub_other_at(fluid_str_t const *fs, fluid_str_t const *other, usize pos)
{
  assert(other != nullptr);
  return fluid_str_rfind_sub_view_at(fs, &make_fluid_str_view(other), pos);
}

__nodiscard static always_inline usize
fluid_str_rfind_sub_view(fluid_str_t const *fs, str_view_t const *sv)
{ return fluid_str_rfind_sub_view_at(fs, sv, fluid_str_npos); }

__nodiscard static always_inline usize
fluid_str_rfind_sub_other(fluid_str_t const *fs, fluid_str_t const *other)
{ return fluid_str_rfind_sub_other_at(fs, other, fluid_str_npos); }

__nodiscard static always_inline usize
fluid_str_find_any_of_view_at(fluid_str_t const *fs, str_view_t const *sv, usize pos)
{
  assert(fs != nullptr);
  assert(sv != nullptr);
  return str_view_find_any_of_other_at(&make_fluid_str_view(fs), sv, pos);
}

__nodiscard static always_inline usize
fluid_str_find_any_of_other_at(fluid_str_t const *fs, fluid_str_t const *other, usize pos)
{
  assert(other != nullptr);
  return fluid_str_find_any_of_view_at(fs, &make_fluid_str_view(other), pos);
}

__nodiscard static always_inline usize
fluid_str_find_any_of_view(fluid_str_t const *fs, str_view_t const *sv)
{ return fluid_str_find_any_of_view_at(fs, sv, 0); }

__nodiscard static always_inline usize
fluid_str_find_any_of_other(fluid_str_t const *fs, fluid_str_t const *other)
{ return fluid_str_find_any_of_other_at(fs, other, 0); }

__nodiscard static always_inline usize
fluid_str_rfind_any_of_view_at(fluid_str_t const *fs, str_view_t const *sv, usize pos)
{
  assert(fs != nullptr);
  assert(sv != nullptr);
  return str_view_rfind_any_of_other_at(&make_fluid_str_view(fs), sv, pos);
}

__nodiscard static always_inline usize
fluid_str_rfind_any_of_other_at(fluid_str_t const *fs, fluid_str_t const *other, usize pos)
{
  assert(other != nullptr);
  return fluid_str_rfind_any_of_view_at(fs, &make_fluid_str_view(other), pos);
}

__nodiscard static always_inline usize
fluid_str_rfind_any_of_view(fluid_str_t const *fs, str_view_t const *sv)
{ return fluid_str_rfind_any_of_view_at(fs, sv, fluid_str_npos); }

__nodiscard static always_inline usize
fluid_str_rfind_any_of_other(fluid_str_t const *fs, fluid_str_t const *other)
{ return fluid_str_rfind_any_of_other_at(fs, other, fluid_str_npos); }

__nodiscard static always_inline usize
fluid_str_find_not_of_view_at(fluid_str_t const *fs, str_view_t const *sv, usize pos)
{
  assert(fs != nullptr);
  assert(sv != nullptr);
  return str_view_find_not_of_other_at(&make_fluid_str_view(fs), sv, pos);
}

__nodiscard static always_inline usize
fluid_str_find_not_of_other_at(fluid_str_t const *fs, fluid_str_t const *other, usize pos)
{
  assert(other != nullptr);
  return fluid_str_find_not_of_view_at(fs, &make_fluid_str_view(other), pos);
}

__nodiscard static always_inline usize
fluid_str_find_not_of_view(fluid_str_t const *fs, str_view_t const *sv)
{ return fluid_str_find_not_of_view_at(fs, sv, 0); }

__nodiscard static always_inline usize
fluid_str_find_not_of_other(fluid_str_t const *fs, fluid_str_t const *other)
{ return fluid_str_find_not_of_other_at(fs, other, 0); }

__nodiscard static always_inline usize
fluid_str_rfind_not_of_view_at(fluid_str_t const *fs, str_view_t const *sv, usize pos)
{
  assert(fs != nullptr);
  assert(sv != nullptr);
  return str_view_rfind_not_of_other_at(&make_fluid_str_view(fs), sv, pos);
}

__nodiscard static always_inline usize
fluid_str_rfind_not_of_other_at(fluid_str_t const *fs, fluid_str_t const *other, usize pos)
{
  assert(other != nullptr);
  return fluid_str_rfind_not_of_view_at(fs, &make_fluid_str_view(other), pos);
}

__nodiscard static always_inline usize
fluid_str_rfind_not_of_view(fluid_str_t const *fs, str_view_t const *sv)
{ return fluid_str_rfind_not_of_view_at(fs, sv, fluid_str_npos); }

__nodiscard static always_inline usize
fluid_str_rfind_not_of_other(fluid_str_t const *fs, fluid_str_t const *other)
{ return fluid_str_rfind_not_of_other_at(fs, other, fluid_str_npos); }

#define fluid_str_compare(fs, s)                   fluid_str_compare_view         ((fs), &make_str_view(s))
#define fluid_str_equal(fs, s)                     fluid_str_equal_view           ((fs), &make_str_view(s))
#define fluid_str_has_prefix(fs, s)                fluid_str_has_prefix_view      ((fs), &make_str_view(s))
#define fluid_str_has_suffix(fs, s)                fluid_str_has_suffix_view      ((fs), &make_str_view(s))
#define fluid_str_find_sub_at(fs, substr, pos)     fluid_str_find_sub_view_at     ((fs), &make_str_view(substr), (pos))
#define fluid_str_find_sub(fs, substr)             fluid_str_find_sub_view        ((fs), &make_str_view(substr))
#define fluid_str_rfind_sub_at(fs, substr, pos)    fluid_str_rfind_sub_view_at    ((fs), &make_str_view(substr), (pos))
#define fluid_str_rfind_sub(fs, substr)            fluid_str_rfind_sub_view       ((fs), &make_str_view(substr))
#define fluid_str_find_any_of_at(fs, accept, pos)  fluid_str_find_any_of_view_at  ((fs), &make_str_view(accept), (pos))
#define fluid_str_find_any_of(fs, accept)          fluid_str_find_any_of_view     ((fs), &make_str_view(accept))
#define fluid_str_rfind_any_of_at(fs, accept, pos) fluid_str_rfind_any_of_view_at ((fs), &make_str_view(accept), (pos))
#define fluid_str_rfind_any_of(fs, accept)         fluid_str_rfind_any_of_view    ((fs), &make_str_view(accept))
#define fluid_str_find_not_of_at(fs, reject, pos)  fluid_str_find_not_of_view_at  ((fs), &make_str_view(reject), (pos))
#define fluid_str_find_not_of(fs, reject)          fluid_str_find_not_of_view     ((fs), &make_str_view(reject))
#define fluid_str_rfind_not_of_at(fs, reject, pos) fluid_str_rfind_not_of_view_at ((fs), &make_str_view(reject), (pos))
#define fluid_str_rfind_not_of(fs, reject)         fluid_str_rfind_not_of_view    ((fs), &make_str_view(reject))

#endif /*<== <== [comparison, prefix/suffix, search] */
#if 1  /*==> ==> [mutators] */

i32
fluid_str_append_char(fluid_str_t *fs, char ch);

i32
fluid_str_append_n(fluid_str_t *fs, char const *s, usize len);

static always_inline i32
fluid_str_append_range(fluid_str_t *fs, char const *b, char const *e)
{
  assert(b <= e);
  return fluid_str_append_n(fs, b, as_usize(it_distance(b, e)));
}

static always_inline i32
fluid_str_append_view(fluid_str_t *fs, str_view_t const *sv)
{
  assert(sv != nullptr);
  return fluid_str_append_n(fs, str_view_data(sv), str_view_size(sv));
}

static always_inline i32
fluid_str_append_other(fluid_str_t *fs, fluid_str_t const *other)
{
  assert(other != nullptr);
  return fluid_str_append_n(fs, __fluid_str_data(other), __fluid_str_size(other));
}

i32
fluid_str_append_vformat(fluid_str_t * restrict fs, char const * restrict fmt, va_list ap)
  __format_printf(2, 0);

i32
fluid_str_append_format(fluid_str_t * restrict fs, char const * restrict fmt, ...)
  __format_printf(2, 3);

__nodiscard i32
fluid_str_insert_n(fluid_str_t *fs, usize pos, char const *s, usize len);

void
fluid_str_erase(fluid_str_t *fs, usize pos, usize count);

void
fluid_str_ltrim(fluid_str_t *fs);

void
fluid_str_rtrim(fluid_str_t *fs);

void
fluid_str_trim(fluid_str_t *fs);

#define fluid_str_append(fs, s)      fluid_str_append_n((fs), (s), generic_str_length(s))
#define fluid_str_insert(fs, pos, s) fluid_str_insert_n((fs), (pos), (s), generic_str_length(s))

#endif /*<== <== [mutators] */
#if 1  /*==> ==> [ownership transfer & stream output] */

__nodiscard char *
fluid_str_release_n(fluid_str_t *fs, usize *out_size);

__nodiscard static always_inline char *
fluid_str_release(fluid_str_t *fs)
{ return fluid_str_release_n(fs, nullptr); }

usize
fwrite_fluid_str(FILE * restrict stream, fluid_str_t const *fs);

i32
fprintf_fluid_str(FILE * restrict stream, fluid_str_t const *fs);

#endif /*<== <== [ownership transfer & stream output] */
#if 1  /*==> ==> [looping] */

#define fluid_str_for_each(it, fs) \
  fluid_arr_for_each(it, fs)

#define fluid_str_idx_each(ix, it, fs) \
  fluid_arr_idx_each(ix, it, fs)

#endif /*<== <== [looping] */
#endif /*<== [public-api] */

#include "../__implementation/config.h"
#if USE_VI_LIB_IMPLEMENTATION
#include <errno.h>

#if 1  /*==> ==> [lifecycle, capacity & assignment] */

fluid_str_t
fluid_str_from_vformat(char const * restrict fmt, va_list ap)
{
  fluid_str_t fs = {0};
  i32         rc = fluid_str_ctor_vformat(&fs, fmt, ap);
  assert_discard(rc == 0);
  return fs;
}

fluid_str_t
fluid_str_from_format(char const * restrict fmt, ...)
{
  va_list ap;
  va_start(ap, fmt);
  fluid_str_t fs = fluid_str_from_vformat(fmt, ap);
  va_end(ap);
  return fs;
}

i32
fluid_str_reserve(fluid_str_t *fs, usize min_capacity)
{
  assert(fs != nullptr);

  if (min_capacity == 0)
    return 0;

  usize raw_min_cap;
  if (unlikely(__builtin_add_overflow(min_capacity, 1, &raw_min_cap)))
    return -EOVERFLOW;

  i32 rc = fluid_arr_reserve(fs, raw_min_cap);
  if (rc < 0)
    return rc;

  __fluid_str_write_nul(fs);
  return 0;
}

i32
fluid_str_shrink_to_fit(fluid_str_t *fs)
{
  assert(fs != nullptr);

  usize const size = __fluid_str_size(fs);
  if (size == 0) {
    fluid_arr_dtor(fs);
    return 0;
  }

  usize const fit_raw_cap = size + 1;
  if (__fluid_str_capacity_raw(fs) == fit_raw_cap)
    return 0;

  char *fit_data = mem_alloc_n(fit_raw_cap, size_of(char));
  if (!fit_data)
    return -errno;

  mem_copy(fit_data, __fluid_str_data(fs), size);
  fit_data[size] = '\0';

  mem_free(__fluid_str_data(fs));
  __fluid_str_data(fs)         = fit_data;
  __fluid_str_capacity_raw(fs) = fit_raw_cap;
  return 0;
}

i32
fluid_str_ctor_n(fluid_str_t *fs, char const *s, usize len)
{
  assert(fs != nullptr);
  assert(s  != nullptr || len == 0);

  mem_zero(fs);
  if (len == 0)
    return 0;

  i32 rc = fluid_str_reserve(fs, len);
  if (rc < 0)
    return rc;

  mem_copy(__fluid_str_data(fs), s, len);
  __fluid_str_size(fs) = len;
  __fluid_str_write_nul(fs);
  return 0;
}

i32
fluid_str_ctor_fill(fluid_str_t *fs, char ch, usize count)
{
  assert(fs != nullptr);

  mem_zero(fs);
  if (count == 0)
    return 0;

  i32 rc = fluid_str_reserve(fs, count);
  if (rc < 0)
    return rc;

  mem_set(__fluid_str_data(fs), as_u8(ch), count);
  __fluid_str_size(fs) = count;
  __fluid_str_write_nul(fs);
  return 0;
}

i32
fluid_str_ctor_vformat(fluid_str_t * restrict fs, char const * restrict fmt, va_list ap)
{
  assert(fs  != nullptr);
  assert(fmt != nullptr);

  va_list apc;
  va_copy(apc, ap);
  i32 const len = vformat_length(fmt, apc);
  va_end(apc);
  if (len < 0)
    return -EINVAL;

  mem_zero(fs);
  if (len == 0)
    return 0;

  usize const ulen = as_usize(len);
  i32 rc = fluid_str_reserve(fs, ulen);
  if (rc < 0)
    return rc;

  vsnprintf(__fluid_str_data(fs), ulen + 1, fmt, ap);
  __fluid_str_size(fs) = ulen;
  return 0;
}

i32
fluid_str_ctor_format(fluid_str_t * restrict fs, char const * restrict fmt, ...)
{
  va_list ap;
  va_start(ap, fmt);
  i32 const rc = fluid_str_ctor_vformat(fs, fmt, ap);
  va_end(ap);
  return rc;
}

i32
fluid_str_assign_n(fluid_str_t *fs, char const *s, usize len)
{
  assert(fs != nullptr);
  assert(s  != nullptr || len == 0);

  if (len == 0) {
    fluid_str_clear(fs);
    return 0;
  }

  /* handle aliasing if `s` points inside `fs`'s own buffer */
  char *data = __fluid_str_data(fs);
  if (data && s >= data && s < data + __fluid_str_capacity_raw(fs)) {
    mem_move(data, s, len);
    __fluid_str_size(fs) = len;
    __fluid_str_write_nul(fs);
    return 0;
  }

  i32 rc = fluid_str_reserve(fs, len);
  if (rc < 0)
    return rc;

  mem_copy(__fluid_str_data(fs), s, len);
  __fluid_str_size(fs) = len;
  __fluid_str_write_nul(fs);
  return 0;
}

#endif /*<== <== [lifecycle, capacity & assignment] */
#if 1  /*==> ==> [mutators] */

i32
fluid_str_append_char(fluid_str_t *fs, char ch)
{
  assert(fs != nullptr);

  usize const old_size = __fluid_str_size(fs);
  usize       new_size;
  if (unlikely(__builtin_add_overflow(old_size, 1, &new_size)))
    return -EOVERFLOW;

  i32 rc = fluid_str_reserve(fs, new_size);
  if (rc < 0)
    return rc;

  char *data       = __fluid_str_data(fs);
  data[old_size]   = ch;
  data[new_size]   = '\0';
  __fluid_str_size(fs) = new_size;
  return 0;
}

i32
fluid_str_append_n(fluid_str_t *fs, char const *s, usize len)
{
  assert(fs != nullptr);
  assert(s  != nullptr || len == 0);

  if (unlikely(len == 0))
    return 0;

  usize const old_size = __fluid_str_size(fs);
  usize       new_size;
  if (unlikely(__builtin_add_overflow(old_size, len, &new_size)))
    return -EOVERFLOW;

  /* preserve offset if `s` aliases inside `fs`'s own buffer before potential reallocation */
  char const *old_data   = __fluid_str_data(fs);
  bool const  is_aliased = (old_data != nullptr)
                        && (s >= old_data)
                        && (s <  old_data + __fluid_str_capacity_raw(fs));
  usize const alias_off  = is_aliased ? as_usize(s - old_data) : 0;

  i32 rc = fluid_str_reserve(fs, new_size);
  if (rc < 0)
    return rc;

  char *data = __fluid_str_data(fs);
  if (is_aliased)
    mem_move(data + old_size, data + alias_off, len);
  else
    mem_copy(data + old_size, s, len);

  data[new_size]       = '\0';
  __fluid_str_size(fs) = new_size;
  return 0;
}

i32
fluid_str_append_vformat(fluid_str_t * restrict fs, char const * restrict fmt, va_list ap)
{
  assert(fs  != nullptr);
  assert(fmt != nullptr);

  va_list apc;
  va_copy(apc, ap);
  i32 const add_len = vformat_length(fmt, apc);
  va_end(apc);
  if (add_len < 0)
    return -EINVAL;

  if (add_len == 0)
    return 0;

  usize const old_size = __fluid_str_size(fs);
  usize const uadd_len = as_usize(add_len);
  usize       new_size;
  if (unlikely(__builtin_add_overflow(old_size, uadd_len, &new_size)))
    return -EOVERFLOW;

  i32 rc = fluid_str_reserve(fs, new_size);
  if (rc < 0)
    return rc;

  vsnprintf(__fluid_str_data(fs) + old_size, uadd_len + 1, fmt, ap);
  __fluid_str_size(fs) = new_size;
  return 0;
}

i32
fluid_str_append_format(fluid_str_t * restrict fs, char const * restrict fmt, ...)
{
  va_list ap;
  va_start(ap, fmt);
  i32 const rc = fluid_str_append_vformat(fs, fmt, ap);
  va_end(ap);
  return rc;
}

i32
fluid_str_insert_n(fluid_str_t *fs, usize pos, char const *s, usize len)
{
  assert(fs != nullptr);
  assert(s  != nullptr || len == 0);

  if (unlikely(len == 0))
    return 0;

  usize const old_size = __fluid_str_size(fs);
  usize       new_size;
  if (unlikely(__builtin_add_overflow(old_size, len, &new_size)))
    return -EOVERFLOW;

  pos = min(pos, old_size);

  char const *old_data   = __fluid_str_data(fs);
  bool const  is_aliased = (old_data != nullptr)
                        && (s >= old_data)
                        && (s <  old_data + __fluid_str_capacity_raw(fs));
  usize const alias_off  = is_aliased ? as_usize(s - old_data) : 0;

  i32 rc = fluid_str_reserve(fs, new_size);
  if (rc < 0)
    return rc;

  char *data = __fluid_str_data(fs);
  if (is_aliased) {
    /* copy aliased source into temporary buffer before shifting `data` */
    char *tmp = mem_alloc(len);
    if (!tmp)
      return -errno;

    mem_copy(tmp, data + alias_off, len);
    if (pos < old_size)
      mem_move(data + pos + len, data + pos, old_size - pos);

    mem_copy(data + pos, tmp, len);
    mem_free(tmp);
  } else {
    if (pos < old_size)
      mem_move(data + pos + len, data + pos, old_size - pos);

    mem_copy(data + pos, s, len);
  }

  data[new_size]       = '\0';
  __fluid_str_size(fs) = new_size;
  return 0;
}

void
fluid_str_erase(fluid_str_t *fs, usize pos, usize count)
{
  assert(fs != nullptr);
  fluid_arr_erase(fs, pos, count);
  __fluid_str_write_nul(fs);
}

void
fluid_str_ltrim(fluid_str_t *fs)
{
  assert(fs != nullptr);

  usize const size = __fluid_str_size(fs);
  if (size == 0)
    return;

  char       *data = __fluid_str_data(fs);
  char const *b    = data;
  char const *e    = data + size;
  __str_range_ltrim_const(&b, e);

  usize const new_size = size - as_usize(it_distance(data, b));
  if (new_size == size)
    return;

  mem_move(data, b, new_size);
  __fluid_str_size(fs) = new_size;
  __fluid_str_write_nul(fs);
}

void
fluid_str_rtrim(fluid_str_t *fs)
{
  assert(fs != nullptr);

  usize const size = __fluid_str_size(fs);
  if (size == 0)
    return;

  char       *data = __fluid_str_data(fs);
  char const *e    = data + size;
  __str_range_rtrim_const(data, &e);

  usize const new_size = as_usize(it_distance(data, e));
  if (new_size == size)
    return;

  __fluid_str_size(fs) = new_size;
  __fluid_str_write_nul(fs);
}

void
fluid_str_trim(fluid_str_t *fs)
{
  assert(fs != nullptr);

  usize const size = __fluid_str_size(fs);
  if (size == 0)
    return;

  char       *data = __fluid_str_data(fs);
  char const *b    = data;
  char const *e    = data + size;
  __str_range_trim_const(&b, &e);

  usize const new_size = as_usize(it_distance(b, e));
  if (new_size == size)
    return;

  if (new_size > 0 && b != data)
    mem_move(data, b, new_size);

  __fluid_str_size(fs) = new_size;
  __fluid_str_write_nul(fs);
}

#endif /*<== <== [mutators] */
#if 1  /*==> ==> [ownership transfer & stream output] */

char *
fluid_str_release_n(fluid_str_t *fs, usize *out_size)
{
  assert(fs != nullptr);

  usize const size = __fluid_str_size(fs);
  char       *data = __fluid_str_data(fs);

  if (data == nullptr) {
    data = mem_zalloc(1);
    if (!data)
      return nullptr;
  }

  if (out_size)
    *out_size = size;

  mem_zero(fs);
  return data;
}

usize
fwrite_fluid_str(FILE * restrict stream, fluid_str_t const *fs)
{
  assert(stream != nullptr);
  assert(fs     != nullptr);

  usize const size = __fluid_str_size(fs);
  if (size == 0)
    return 0;

  return fwrite(__fluid_str_data(fs), size_of(char), size, stream);
}

__nodiscard i32
fprintf_fluid_str(FILE * restrict stream, fluid_str_t const *fs)
{
  assert(stream != nullptr);
  assert(fs     != nullptr);

  usize const size = __fluid_str_size(fs);
  if (size == 0)
    return 0;

  return fprintf(stream, fluid_str_pr_fmt, fluid_str_pr_arg(fs));
}

#endif /*<== <== [ownership transfer & stream output] */

#if USE_VI_LIB_IMPLEMENTATION_EMBEDDED_TESTS
#include "../__implementation/embedded_test.h"

static i32
__vi_lib_test_fluid_str_ctor_vfmt(fluid_str_t * restrict fs, char const * restrict fmt, ...)
{
  va_list ap;
  va_start(ap, fmt);
  i32 const rc = fluid_str_ctor_vformat(fs, fmt, ap);
  va_end(ap);
  return rc;
}

declare_implementation_embedded_test(fluid_str_lifecycle_and_assignment)
{
  /* zero-initialized empty state */
  fluid_str_t empty = {0};
  expect_true(fluid_str_empty(&empty));
  expect_eq(fluid_str_size(&empty),     0u);
  expect_eq(fluid_str_length(&empty),   0u);
  expect_eq(fluid_str_capacity(&empty), 0u);
  expect_eq(fluid_str_data(&empty),     nullptr);

  /* `fluid_str_ctor` & `fluid_str_ctor_n` (including embedded NULs) */
  fluid_str_t s1;
  assert_eq(fluid_str_ctor(&s1, "hello"), 0);
  expect_false(fluid_str_empty(&s1));
  expect_eq(fluid_str_size(&s1),     5u);
  expect_eq(fluid_str_length(&s1),   5u);
  expect_ge(fluid_str_capacity(&s1), 5u);
  expect_eq(fluid_str_first(&s1),    'h');
  expect_eq(fluid_str_last(&s1),     'o');
  expect_eq(fluid_str_at(&s1, 1),    'e');
  expect_true(fluid_str_equal(&s1,   "hello"));

  fluid_str_t bin;
  assert_eq(fluid_str_ctor_n(&bin, "ab\0cd", 5), 0);
  expect_eq(fluid_str_size(&bin), 5u);
  expect_eq(fluid_str_at(&bin, 2), '\0');
  expect_eq(fluid_str_at(&bin, 4), 'd');
  fluid_str_dtor(&bin);

  /* `fluid_str_ctor_range`, `fluid_str_ctor_view`, `fluid_str_ctor_other` */
  char const *src = "vi-lib";
  fluid_str_t s_rng;
  assert_eq(fluid_str_ctor_range(&s_rng, src, src + 2), 0);
  expect_true(fluid_str_equal(&s_rng, "vi"));
  fluid_str_dtor(&s_rng);

  str_view_t sv = make_str_view("view_text");
  fluid_str_t s_view;
  assert_eq(fluid_str_ctor_view(&s_view, &sv), 0);
  expect_true(fluid_str_equal(&s_view, "view_text"));
  fluid_str_dtor(&s_view);

  fluid_str_t s_copy;
  assert_eq(fluid_str_ctor_other(&s_copy, &s1), 0);
  expect_true(fluid_str_equal_other(&s_copy, &s1));
  fluid_str_dtor(&s_copy);

  /* `fluid_str_ctor_fill`, `fluid_str_ctor_format`, `fluid_str_ctor_vformat` */
  fluid_str_t s_fill;
  assert_eq(fluid_str_ctor_fill(&s_fill, '*', 4), 0);
  expect_true(fluid_str_equal(&s_fill, "****"));
  fluid_str_dtor(&s_fill);

  fluid_str_t s_fmt;
  assert_eq(fluid_str_ctor_format(&s_fmt, "%s-%d", "item", 7), 0);
  expect_true(fluid_str_equal(&s_fmt, "item-7"));
  fluid_str_dtor(&s_fmt);

  fluid_str_t s_vfmt;
  assert_eq(__vi_lib_test_fluid_str_ctor_vfmt(&s_vfmt, "%02x:%02x", 0xau, 0xffu), 0);
  expect_true(fluid_str_equal(&s_vfmt, "0a:ff"));
  fluid_str_dtor(&s_vfmt);

  /* `fluid_str_from*` */
  fluid_str_t from_lit = fluid_str_from("from_lit");
  expect_true(fluid_str_equal(&from_lit, "from_lit"));
  fluid_str_dtor(&from_lit);

  fluid_str_t from_n = fluid_str_from_n("from_n_extra", 6);
  expect_true(fluid_str_equal(&from_n, "from_n"));
  fluid_str_dtor(&from_n);

  char const *from_src = "range_demo";
  fluid_str_t from_rng = fluid_str_from_range(from_src, from_src + 5);
  expect_true(fluid_str_equal(&from_rng, "range"));
  fluid_str_dtor(&from_rng);

  str_view_t from_sv = make_str_view("from_sv");
  fluid_str_t from_view = fluid_str_from_view(&from_sv);
  expect_true(fluid_str_equal(&from_view, "from_sv"));
  fluid_str_dtor(&from_view);

  fluid_str_t from_other = fluid_str_from_other(&s1);
  expect_true(fluid_str_equal_other(&from_other, &s1));
  fluid_str_dtor(&from_other);

  fluid_str_t from_fill = fluid_str_from_fill('+', 3);
  expect_true(fluid_str_equal(&from_fill, "+++"));
  fluid_str_dtor(&from_fill);

  fluid_str_t from_fmt = fluid_str_from_format("%s=%d", "x", 9);
  expect_true(fluid_str_equal(&from_fmt, "x=9"));
  fluid_str_dtor(&from_fmt);

  /* `fluid_str_reserve`, `fluid_str_shrink_to_fit`, `fluid_str_clear` & `fluid_str_assign*` */
  assert_eq(fluid_str_reserve(&s1, 32), 0);
  expect_ge(fluid_str_capacity(&s1), 32u);
  expect_true(fluid_str_equal(&s1, "hello"));

  assert_eq(fluid_str_shrink_to_fit(&s1), 0);
  expect_eq(fluid_str_capacity(&s1), 5u);

  /* self-aliased `fluid_str_assign_n` */
  assert_eq(fluid_str_assign_n(&s1, fluid_str_data(&s1) + 1, 3), 0);
  expect_true(fluid_str_equal(&s1, "ell"));

  assert_eq(fluid_str_assign(&s1, "assigned"), 0);
  expect_true(fluid_str_equal(&s1, "assigned"));

  str_view_t sv2 = make_str_view("from_view");
  assert_eq(fluid_str_assign_view(&s1, &sv2), 0);
  expect_true(fluid_str_equal(&s1, "from_view"));

  fluid_str_t other;
  assert_eq(fluid_str_ctor(&other, "from_other"), 0);
  assert_eq(fluid_str_assign_other(&s1, &other), 0);
  expect_true(fluid_str_equal(&s1, "from_other"));
  fluid_str_dtor(&other);

  fluid_str_clear(&s1);
  expect_true(fluid_str_empty(&s1));
  expect_eq(fluid_str_data(&s1)[0], '\0');

  fluid_str_dtor(&s1);
  expect_eq(fluid_str_data(&s1), nullptr);
  expect_eq(fluid_str_capacity(&s1), 0u);
}

declare_implementation_embedded_test(fluid_str_comparison_and_search)
{
  fluid_str_t a;
  fluid_str_t b;
  fluid_str_t ab;
  assert_eq(fluid_str_ctor(&a,  "abc"), 0);
  assert_eq(fluid_str_ctor(&b,  "abd"), 0);
  assert_eq(fluid_str_ctor(&ab, "ab"),  0);

  str_view_t sv_abc = make_str_view("abc");

  /* `fluid_str_compare*` & `fluid_str_equal*` */
  expect_eq(fluid_str_compare(&a,        "abc"),   0);
  expect_eq(fluid_str_compare_view(&a,   &sv_abc), 0);
  expect_lt(fluid_str_compare_other(&a,  &b),      0);
  expect_gt(fluid_str_compare_other(&b,  &a),      0);
  expect_lt(fluid_str_compare_other(&ab, &a),      0);

  expect_true(fluid_str_equal(&a,        "abc"));
  expect_true(fluid_str_equal_view(&a,   &sv_abc));
  expect_false(fluid_str_equal(&a,       "abcd"));
  expect_false(fluid_str_equal_other(&a, &b));

  fluid_str_dtor(&ab);
  fluid_str_dtor(&b);
  fluid_str_dtor(&a);

  /* `fluid_str_has_prefix*` & `fluid_str_has_suffix*` */
  fluid_str_t path;
  fluid_str_t pfx;
  fluid_str_t sfx;
  assert_eq(fluid_str_ctor(&path, "vi-lib/string/fluid.h"), 0);
  assert_eq(fluid_str_ctor(&pfx,  "vi-lib/"),               0);
  assert_eq(fluid_str_ctor(&sfx,  "fluid.h"),               0);

  str_view_t sv_pfx = make_str_view("vi-lib/");
  str_view_t sv_sfx = make_str_view("fluid.h");

  expect_true(fluid_str_has_prefix(&path,       "vi-lib/"));
  expect_true(fluid_str_has_prefix_view(&path,  &sv_pfx));
  expect_true(fluid_str_has_prefix_other(&path, &pfx));
  expect_true(fluid_str_has_prefix_char(&path,  'v'));
  expect_false(fluid_str_has_prefix(&path,      "string/"));

  expect_true(fluid_str_has_suffix(&path,       "fluid.h"));
  expect_true(fluid_str_has_suffix_view(&path,  &sv_sfx));
  expect_true(fluid_str_has_suffix_other(&path, &sfx));
  expect_true(fluid_str_has_suffix_char(&path,  'h'));
  expect_false(fluid_str_has_suffix(&path,      "view.h"));

  fluid_str_dtor(&sfx);
  fluid_str_dtor(&pfx);
  fluid_str_dtor(&path);

  /* `fluid_str_[r]find*` */
  fluid_str_t fs;
  fluid_str_t sub;
  fluid_str_t set;
  fluid_str_t rej;
  assert_eq(fluid_str_ctor(&fs,  "abracadabra"), 0);
  assert_eq(fluid_str_ctor(&sub, "bra"),         0);
  assert_eq(fluid_str_ctor(&set, "cd"),          0);
  assert_eq(fluid_str_ctor(&rej, "abr"),         0);

  str_view_t sv_sub = make_str_view("bra");
  str_view_t sv_set = make_str_view("cd");
  str_view_t sv_rej = make_str_view("abr");

  expect_eq(fluid_str_find(&fs,    'r'),      2u);
  expect_eq(fluid_str_find_at(&fs, 'a', 1),   3u);
  expect_eq(fluid_str_find(&fs,    'z'),      fluid_str_npos);

  expect_eq(fluid_str_rfind(&fs,    'a'),     10u);
  expect_eq(fluid_str_rfind_at(&fs, 'a', 5),  5u);
  expect_eq(fluid_str_rfind(&fs,    'z'),     fluid_str_npos);

  expect_eq(fluid_str_find_sub(&fs,           "bra"),     1u);
  expect_eq(fluid_str_find_sub_view(&fs,      &sv_sub),   1u);
  expect_eq(fluid_str_find_sub_other(&fs,     &sub),      1u);
  expect_eq(fluid_str_find_sub_at(&fs,        "bra", 2),  8u);

  expect_eq(fluid_str_rfind_sub(&fs,          "bra"),     8u);
  expect_eq(fluid_str_rfind_sub_view(&fs,     &sv_sub),   8u);
  expect_eq(fluid_str_rfind_sub_other(&fs,    &sub),      8u);
  expect_eq(fluid_str_rfind_sub_at(&fs,       "bra", 7),  1u);

  expect_eq(fluid_str_find_any_of(&fs,        "cd"),      4u);
  expect_eq(fluid_str_find_any_of_view(&fs,   &sv_set),   4u);
  expect_eq(fluid_str_find_any_of_other(&fs,  &set),      4u);

  expect_eq(fluid_str_rfind_any_of(&fs,       "cd"),      6u);
  expect_eq(fluid_str_rfind_any_of_view(&fs,  &sv_set),   6u);
  expect_eq(fluid_str_rfind_any_of_other(&fs, &set),      6u);

  expect_eq(fluid_str_find_not_of(&fs,        "abr"),     4u);
  expect_eq(fluid_str_find_not_of_view(&fs,   &sv_rej),   4u);
  expect_eq(fluid_str_find_not_of_other(&fs,  &rej),      4u);

  expect_eq(fluid_str_rfind_not_of(&fs,       "abr"),     6u);
  expect_eq(fluid_str_rfind_not_of_view(&fs,  &sv_rej),   6u);
  expect_eq(fluid_str_rfind_not_of_other(&fs, &rej),      6u);

  fluid_str_dtor(&rej);
  fluid_str_dtor(&set);
  fluid_str_dtor(&sub);
  fluid_str_dtor(&fs);
}

static i32
__vi_lib_test_fluid_str_append_vfmt(fluid_str_t * restrict fs, char const * restrict fmt, ...)
{
  va_list ap;
  va_start(ap, fmt);
  i32 const rc = fluid_str_append_vformat(fs, fmt, ap);
  va_end(ap);
  return rc;
}

declare_implementation_embedded_test(fluid_str_mutators)
{
  fluid_str_t fs = {0};

  /* `fluid_str_append*` (char, literal, range, view, other, format, vformat, aliased) */
  assert_eq(fluid_str_append_char(&fs, 'H'), 0);
  assert_eq(fluid_str_append(&fs, "ello"), 0);

  char const *tail = " World!!";
  assert_eq(fluid_str_append_range(&fs, tail, tail + 6), 0);

  str_view_t bang = make_str_view("!");
  assert_eq(fluid_str_append_view(&fs, &bang), 0);
  expect_true(fluid_str_equal(&fs, "Hello World!"));

  /* self-aliased append */
  assert_eq(fluid_str_append_n(&fs, fluid_str_data(&fs), 5), 0);
  expect_true(fluid_str_equal(&fs, "Hello World!Hello"));

  fluid_str_t suffix;
  assert_eq(fluid_str_ctor(&suffix, " #"), 0);
  assert_eq(fluid_str_append_other(&fs, &suffix), 0);
  fluid_str_dtor(&suffix);

  assert_eq(fluid_str_append_format(&fs, "%d", 1), 0);
  assert_eq(__vi_lib_test_fluid_str_append_vfmt(&fs, "-%02x", 0xbu), 0);
  expect_true(fluid_str_equal(&fs, "Hello World!Hello #1-0b"));

  /* `fluid_str_insert*` (including self-aliased insert) & `fluid_str_erase` */
  assert_eq(fluid_str_assign(&fs, "ac"), 0);
  assert_eq(fluid_str_insert(&fs, 1, "b"), 0);
  expect_true(fluid_str_equal(&fs, "abc"));

  assert_eq(fluid_str_insert_n(&fs, 1, fluid_str_data(&fs), 3), 0);
  expect_true(fluid_str_equal(&fs, "aabcbc"));

  fluid_str_erase(&fs, 1, 3);
  expect_true(fluid_str_equal(&fs, "abc"));

  /* `fluid_str_ltrim`, `fluid_str_rtrim`, `fluid_str_trim` */
  assert_eq(fluid_str_assign(&fs, " \t\n  vi-lib \r\n "), 0);
  fluid_str_ltrim(&fs);
  expect_true(fluid_str_equal(&fs, "vi-lib \r\n "));
  fluid_str_rtrim(&fs);
  expect_true(fluid_str_equal(&fs, "vi-lib"));

  assert_eq(fluid_str_assign(&fs, "\t  padded  \n"), 0);
  fluid_str_trim(&fs);
  expect_true(fluid_str_equal(&fs, "padded"));

  assert_eq(fluid_str_assign(&fs, " \t\r\n "), 0);
  fluid_str_trim(&fs);
  expect_true(fluid_str_empty(&fs));

  fluid_str_dtor(&fs);
}

declare_implementation_embedded_test(fluid_str_release_and_io)
{
  /* `fluid_str_release` & `fluid_str_release_n` on empty and populated strings */
  fluid_str_t empty = {0};
  usize len = 99;
  char *empty_buf = fluid_str_release_n(&empty, &len);
  assert_ne(empty_buf, nullptr);
  expect_eq(len, 0u);
  expect_eq(empty_buf[0], '\0');
  mem_free(empty_buf);

  fluid_str_t fs;
  assert_eq(fluid_str_ctor(&fs, "released_text"), 0);

  /* `fluid_str_for_each` & `fluid_str_idx_each` */
  char collected[16] = {0};
  usize idx = 0;
  char *it = nullptr;
  fluid_str_idx_each(idx, it, &fs)
    collected[idx] = *it;
  expect_true(str_equal(collected, "released_text"));

  usize sum = 0;
  fluid_str_for_each(it, &fs)
    sum += 1;
  expect_eq(sum, 13u);

  /* `fwrite_fluid_str` & `fprintf_fluid_str` via `tmpfile()` */
  FILE *tmp = tmpfile();
  if (tmp != nullptr) {
    expect_eq(fwrite_fluid_str(tmp, &fs), 13u);
    expect_eq(fprintf_fluid_str(tmp, &fs), 13);

    rewind(tmp);
    char read_buf[32] = {0};
    expect_eq(fread(read_buf, 1, 26, tmp), 26u);
    expect_true(str_equal(read_buf, "released_textreleased_text"));
    fclose(tmp);
  }

  /* ownership transfer resets `fs` */
  char *owned = fluid_str_release_n(&fs, &len);
  assert_ne(owned, nullptr);
  expect_eq(len, 13u);
  expect_true(str_equal(owned, "released_text"));
  expect_true(fluid_str_empty(&fs));
  expect_eq(fluid_str_data(&fs), nullptr);
  expect_eq(fluid_str_capacity(&fs), 0u);

  mem_free(owned);
  fluid_str_dtor(&fs);
}

#endif // USE_VI_LIB_IMPLEMENTATION_EMBEDDED_TESTS
#endif // USE_VI_LIB_IMPLEMENTATION
#endif // __VI_STRING__FLUID_H
