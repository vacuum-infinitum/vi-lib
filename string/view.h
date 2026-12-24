// Copyright (c) 2026 vacuum-infinitum
// SPDX-License-Identifier: MIT

#ifndef __VI_STRING__VIEW_H
#define __VI_STRING__VIEW_H

#include "../memory/allocator.h"
#include "../memory/view.h"
#include "range_operations.h"
#include "operations.h"

typedef struct_mem_view(str_view, char const) str_view_t;

#if 1  /*>> mem_view wrappers & formatting */

#define str_view_npos mem_view_npos

__nodiscard static always_inline char const *
str_view_data(str_view_t const *sv)
{
  assert(sv != nullptr);
  return mem_view_data(sv);
}

__nodiscard static always_inline usize
str_view_size(str_view_t const *sv)
{
  assert(sv != nullptr);
  return mem_view_size(sv);
}

__nodiscard static always_inline usize
str_view_length(str_view_t const *sv)
{
  return str_view_size(sv);
}

__nodiscard static always_inline bool
str_view_empty(str_view_t const *sv)
{
  assert(sv != nullptr);
  return mem_view_empty(sv);
}

__nodiscard static always_inline char
str_view_at(str_view_t const *sv, usize i)
{
  assert(sv != nullptr);
  return mem_view_at(sv, i);
}

__nodiscard static always_inline char
str_view_first(str_view_t const *sv)
{
  assert(sv != nullptr);
  return mem_view_first(sv);
}

__nodiscard static always_inline char
str_view_last(str_view_t const *sv)
{
  assert(sv != nullptr);
  return mem_view_last(sv);
}

__nodiscard static always_inline char const *
str_view_it_at(str_view_t const *sv, usize i)
{
  assert(sv != nullptr);
  return mem_view_it_at(sv, i);
}

__nodiscard static always_inline char const *
str_view_it_begin(str_view_t const *sv)
{
  assert(sv != nullptr);
  return mem_view_it_begin(sv);
}

__nodiscard static always_inline char const *
str_view_it_end(str_view_t const *sv)
{
  assert(sv != nullptr);
  return mem_view_it_end(sv);
}

__nodiscard static always_inline char const *
str_view_it_penult(str_view_t const *sv)
{
  assert(sv != nullptr);
  return mem_view_it_penult(sv);
}

__nodiscard static always_inline usize
str_view_it_index(str_view_t const *sv, char const *it)
{
  assert(sv != nullptr);
  return mem_view_it_index(sv, it);
}

#define str_view_init_n(str, len)       mem_view_init(str, len)
#define str_view_init(str)              mem_view_init(str, generic_str_length(str))
#define str_view_init_range(begin, end) mem_view_init_range(begin, end)
#define str_view_init_other(other)      mem_view_init_other(other)

#define make_str_view_n(str, len)       make_mem_view_v(str_view_t, str, len)
#define make_str_view(str)              make_mem_view_v(str_view_t, str, generic_str_length(str))
#define make_str_view_range(begin, end) make_mem_view_range_v(str_view_t, begin, end)
#define make_str_view_other(other)      make_mem_view_other_v(str_view_t, other)
#define make_str_view_char(ch)          make_str_view_n(char2s(ch), 1)

static always_inline void
str_view_assign_n(str_view_t *sv, char const *s, usize len)
{
  assert(sv != nullptr);
  mem_view_assign(sv, s, len);
}

#define str_view_assign(sv, str) \
  str_view_assign_n((sv), (str), generic_str_length(str))

static always_inline void
str_view_assign_range(str_view_t *sv, char const *b, char const *e)
{
  assert(sv != nullptr);
  assert(b  <= e);
  mem_view_assign_range(sv, b, e);
}

static always_inline void
str_view_assign_other(str_view_t *sv, str_view_t const *other)
{
  assert(sv    != nullptr);
  assert(other != nullptr);
  mem_view_assign_other(sv, other);
}

__nodiscard static always_inline str_view_t
str_view_lsub(str_view_t const *sv, usize count)
{
  assert(sv != nullptr);
  return mem_view_lsub(sv, count);
}

__nodiscard static always_inline str_view_t
str_view_rsub(str_view_t const *sv, usize count)
{
  assert(sv != nullptr);
  return mem_view_rsub(sv, count);
}

__nodiscard static always_inline str_view_t
str_view_sub(str_view_t const *sv, usize offset, usize count)
{
  assert(sv != nullptr);
  return mem_view_sub(sv, offset, count);
}

static always_inline void
str_view_lclip(str_view_t *sv, usize count)
{
  assert(sv != nullptr);
  mem_view_lclip(sv, count);
}

static always_inline void
str_view_rclip(str_view_t *sv, usize count)
{
  assert(sv != nullptr);
  mem_view_rclip(sv, count);
}

static always_inline void
str_view_clip(str_view_t *sv, usize count)
{
  assert(sv != nullptr);
  mem_view_clip(sv, count);
}

#define str_view_lclip_while(sv, x_i, cond) mem_view_lclip_while(sv, x_i, cond)
#define str_view_rclip_while(sv, x_i, cond) mem_view_rclip_while(sv, x_i, cond)

#define str_view_for_each(ch, sv)           mem_view_for_each(ch, sv)
#define str_view_idx_each(index, ch, sv)    mem_view_idx_each(index, ch, sv)


#define _str_view_pr_arg(__sv, sv)            \
({                                            \
  auto_type __sv = (sv);                      \
  assert(str_view_size(__sv) <= __INT_MAX__); \
  as_i32(str_view_size(__sv));                \
}), str_view_data(sv)

#define str_view_pr_fmt     "%.*s"
#define str_view_pr_arg(sv) _str_view_pr_arg(UNISYM, sv)

#endif /*<< mem_view wrappers & formatting */

#if 1  /*>> conversion */

__nodiscard char *
str_view_to_str(str_view_t const *sv);

#endif /*<< conversion */

#if 1  /*>> comparison & prefix/suffix */

__nodiscard static always_inline i32
str_view_compare_other(str_view_t const *sv, str_view_t const *other)
{
  assert(sv    != nullptr);
  assert(other != nullptr);
  return str_range_compare(str_view_it_begin(sv),    str_view_it_end(sv),
                           str_view_it_begin(other), str_view_it_end(other));
}

#define str_view_compare(sv, s) \
  str_view_compare_other((sv), &make_str_view(s))

__nodiscard static always_inline bool
str_view_equal_other(str_view_t const *sv, str_view_t const *other)
{
  assert(sv    != nullptr);
  assert(other != nullptr);
  usize const len = str_view_size(sv);
  return len == str_view_size(other)
      && mem_equal_n(str_view_data(sv), str_view_data(other), len);
}

#define str_view_equal(sv, s) \
  str_view_equal_other((sv), &make_str_view(s))

__nodiscard static always_inline bool
str_view_has_prefix_other(str_view_t const *sv, str_view_t const *other)
{
  assert(sv    != nullptr);
  assert(other != nullptr);
  usize const prefix_len = str_view_size(other);
  return str_view_size(sv) >= prefix_len
      && mem_equal_n(str_view_data(sv), str_view_data(other), prefix_len);
}

#define str_view_has_prefix(sv, s) \
  str_view_has_prefix_other((sv), &make_str_view(s))

__nodiscard static always_inline bool
str_view_has_prefix_char(str_view_t const *sv, char ch)
{
  assert(sv != nullptr);
  return !str_view_empty(sv) && str_view_first(sv) == ch;
}

__nodiscard static always_inline bool
str_view_has_suffix_other(str_view_t const *sv, str_view_t const *other)
{
  assert(sv    != nullptr);
  assert(other != nullptr);
  usize const len        = str_view_size(sv);
  usize const suffix_len = str_view_size(other);
  return len >= suffix_len
      && mem_equal_n(str_view_data(sv) + (len - suffix_len), str_view_data(other), suffix_len);
}

#define str_view_has_suffix(sv, s) \
  str_view_has_suffix_other((sv), &make_str_view(s))

__nodiscard static always_inline bool
str_view_has_suffix_char(str_view_t const *sv, char ch)
{
  assert(sv != nullptr);
  return !str_view_empty(sv) && str_view_last(sv) == ch;
}

#endif /*<< comparison & prefix/suffix */

#if 1  /*>> search */

__nodiscard usize
str_view_find_at(str_view_t const *sv, char ch, usize pos);

__nodiscard static always_inline usize
str_view_find(str_view_t const *sv, char ch)
{
  return str_view_find_at(sv, ch, 0);
}

__nodiscard usize
str_view_rfind_at(str_view_t const *sv, char ch, usize pos);

__nodiscard static always_inline usize
str_view_rfind(str_view_t const *sv, char ch)
{
  return str_view_rfind_at(sv, ch, str_view_npos);
}

__nodiscard usize
str_view_find_sub_other_at(str_view_t const *sv, str_view_t const *other, usize pos);

#define str_view_find_sub_at(sv, substr, pos) \
  str_view_find_sub_other_at((sv), &make_str_view(substr), (pos))

__nodiscard static always_inline usize
str_view_find_sub_other(str_view_t const *sv, str_view_t const *other)
{
  return str_view_find_sub_other_at(sv, other, 0);
}

#define str_view_find_sub(sv, substr) \
  str_view_find_sub_other((sv), &make_str_view(substr))

__nodiscard usize
str_view_rfind_sub_other_at(str_view_t const *sv, str_view_t const *other, usize pos);

#define str_view_rfind_sub_at(sv, substr, pos) \
  str_view_rfind_sub_other_at((sv), &make_str_view(substr), (pos))

__nodiscard static always_inline usize
str_view_rfind_sub_other(str_view_t const *sv, str_view_t const *other)
{
  return str_view_rfind_sub_other_at(sv, other, str_view_npos);
}

#define str_view_rfind_sub(sv, substr) \
  str_view_rfind_sub_other((sv), &make_str_view(substr))

__nodiscard usize
str_view_find_any_of_other_at(str_view_t const *sv, str_view_t const *other, usize pos);

#define str_view_find_any_of_at(sv, accept, pos) \
  str_view_find_any_of_other_at((sv), &make_str_view(accept), (pos))

__nodiscard static always_inline usize
str_view_find_any_of_other(str_view_t const *sv, str_view_t const *other)
{
  return str_view_find_any_of_other_at(sv, other, 0);
}

#define str_view_find_any_of(sv, accept) \
  str_view_find_any_of_other((sv), &make_str_view(accept))

__nodiscard usize
str_view_rfind_any_of_other_at(str_view_t const *sv, str_view_t const *other, usize pos);

#define str_view_rfind_any_of_at(sv, accept, pos) \
  str_view_rfind_any_of_other_at((sv), &make_str_view(accept), (pos))

__nodiscard static always_inline usize
str_view_rfind_any_of_other(str_view_t const *sv, str_view_t const *other)
{
  return str_view_rfind_any_of_other_at(sv, other, str_view_npos);
}

#define str_view_rfind_any_of(sv, accept) \
  str_view_rfind_any_of_other((sv), &make_str_view(accept))

__nodiscard usize
str_view_find_not_of_other_at(str_view_t const *sv, str_view_t const *other, usize pos);

#define str_view_find_not_of_at(sv, reject, pos) \
  str_view_find_not_of_other_at((sv), &make_str_view(reject), (pos))

__nodiscard static always_inline usize
str_view_find_not_of_other(str_view_t const *sv, str_view_t const *other)
{
  return str_view_find_not_of_other_at(sv, other, 0);
}

#define str_view_find_not_of(sv, reject) \
  str_view_find_not_of_other((sv), &make_str_view(reject))

__nodiscard usize
str_view_rfind_not_of_other_at(str_view_t const *sv, str_view_t const *other, usize pos);

#define str_view_rfind_not_of_at(sv, reject, pos) \
  str_view_rfind_not_of_other_at((sv), &make_str_view(reject), (pos))

__nodiscard static always_inline usize
str_view_rfind_not_of_other(str_view_t const *sv, str_view_t const *other)
{
  return str_view_rfind_not_of_other_at(sv, other, str_view_npos);
}

#define str_view_rfind_not_of(sv, reject) \
  str_view_rfind_not_of_other((sv), &make_str_view(reject))

#endif /*<< search */

#if 1  /*>> trimming */

static always_inline void
str_view_ltrim(str_view_t *sv)
{
  assert(sv != nullptr);
  char const *b = str_view_it_begin(sv);
  char const *e = str_view_it_end(sv);
  __str_range_ltrim_const(&b, e);
  str_view_assign_range(sv, b, e);
}

static always_inline void
str_view_rtrim(str_view_t *sv)
{
  assert(sv != nullptr);
  char const *b = str_view_it_begin(sv);
  char const *e = str_view_it_end(sv);
  __str_range_rtrim_const(b, &e);
  str_view_assign_range(sv, b, e);
}

static always_inline void
str_view_trim(str_view_t *sv)
{
  assert(sv != nullptr);
  char const *b = str_view_it_begin(sv);
  char const *e = str_view_it_end(sv);
  __str_range_trim_const(&b, &e);
  str_view_assign_range(sv, b, e);
}

#endif /*<< trimming */

#include "../__implementation/config.h"
#if USE_VI_LIB_IMPLEMENTATION

#if 1  /*>> conversion */

char *
str_view_to_str(str_view_t const *sv)
{
  assert(sv != nullptr);

  usize const len = str_view_size(sv);
  char       *dst;

  if (!mem_alloc_n_at(&dst, len + 1))
    return nullptr;

  if (len > 0)
    mem_copy(dst, str_view_data(sv), len);

  dst[len] = '\0';
  return dst;
}

#endif /*<< conversion */

#if 1  /*>> search */

usize
str_view_find_at(str_view_t const *sv, char ch, usize pos)
{
  assert(sv != nullptr);

  usize const size = str_view_size(sv);
  if (unlikely(pos >= size))
    return str_view_npos;

  char const *b   = str_view_it_begin(sv);
  char const *e   = str_view_it_end(sv);
  char const *hit = __str_range_find(b + pos, e, ch);
  return (hit != e) ? as_usize(it_distance(b, hit)) : str_view_npos;
}

usize
str_view_rfind_at(str_view_t const *sv, char ch, usize pos)
{
  assert(sv != nullptr);

  usize const size = str_view_size(sv);
  if (unlikely(size == 0))
    return str_view_npos;

  char const *b     = str_view_it_begin(sv);
  char const *sub_e = b + min(pos, size - 1) + 1;
  char const *hit   = __str_range_rfind(b, sub_e, ch);
  return (hit != sub_e) ? as_usize(it_distance(b, hit)) : str_view_npos;
}

usize
str_view_find_sub_other_at(str_view_t const *sv, str_view_t const *other, usize pos)
{
  assert(sv    != nullptr);
  assert(other != nullptr);

  usize const size     = str_view_size(sv);
  usize const sub_size = str_view_size(other);
  if (unlikely(pos > size || sub_size > size - pos))
    return str_view_npos;
  if (unlikely(sub_size == 0))
    return pos;

  char const *b   = str_view_it_begin(sv);
  char const *e   = str_view_it_end(sv);
  char const *hit = __str_range_find_sub(b + pos, e, str_view_it_begin(other), str_view_it_end(other));
  return (hit != e) ? as_usize(it_distance(b, hit)) : str_view_npos;
}

usize
str_view_rfind_sub_other_at(str_view_t const *sv, str_view_t const *other, usize pos)
{
  assert(sv    != nullptr);
  assert(other != nullptr);

  usize const size     = str_view_size(sv);
  usize const sub_size = str_view_size(other);
  if (unlikely(sub_size > size))
    return str_view_npos;
  if (unlikely(sub_size == 0))
    return min(pos, size);

  char const *b     = str_view_it_begin(sv);
  char const *sub_e = b + min(pos, size - sub_size) + sub_size;
  char const *hit   = __str_range_rfind_sub(b, sub_e, str_view_it_begin(other), str_view_it_end(other));
  return (hit != sub_e) ? as_usize(it_distance(b, hit)) : str_view_npos;
}

usize
str_view_find_any_of_other_at(str_view_t const *sv, str_view_t const *other, usize pos)
{
  assert(sv    != nullptr);
  assert(other != nullptr);

  usize const size = str_view_size(sv);
  if (unlikely(pos >= size || str_view_empty(other)))
    return str_view_npos;

  char const *b   = str_view_it_begin(sv);
  char const *e   = str_view_it_end(sv);
  char const *hit = __str_range_find_any_of(b + pos, e, str_view_it_begin(other), str_view_it_end(other));
  return (hit != e) ? as_usize(it_distance(b, hit)) : str_view_npos;
}

usize
str_view_rfind_any_of_other_at(str_view_t const *sv, str_view_t const *other, usize pos)
{
  assert(sv    != nullptr);
  assert(other != nullptr);

  usize const size = str_view_size(sv);
  if (unlikely(size == 0 || str_view_empty(other)))
    return str_view_npos;

  char const *b     = str_view_it_begin(sv);
  char const *sub_e = b + min(pos, size - 1) + 1;
  char const *hit   = __str_range_rfind_any_of(b, sub_e, str_view_it_begin(other), str_view_it_end(other));
  return (hit != sub_e) ? as_usize(it_distance(b, hit)) : str_view_npos;
}

usize
str_view_find_not_of_other_at(str_view_t const *sv, str_view_t const *other, usize pos)
{
  assert(sv    != nullptr);
  assert(other != nullptr);

  usize const size = str_view_size(sv);
  if (unlikely(pos >= size))
    return str_view_npos;
  if (unlikely(str_view_empty(other)))
    return pos;

  char const *b   = str_view_it_begin(sv);
  char const *e   = str_view_it_end(sv);
  char const *hit = __str_range_find_not_of(b + pos, e, str_view_it_begin(other), str_view_it_end(other));
  return (hit != e) ? as_usize(it_distance(b, hit)) : str_view_npos;
}

usize
str_view_rfind_not_of_other_at(str_view_t const *sv, str_view_t const *other, usize pos)
{
  assert(sv    != nullptr);
  assert(other != nullptr);

  usize const size = str_view_size(sv);
  if (unlikely(size == 0))
    return str_view_npos;

  usize const idx = min(pos, size - 1);
  if (unlikely(str_view_empty(other)))
    return idx;

  char const *b     = str_view_it_begin(sv);
  char const *sub_e = b + idx + 1;
  char const *hit   = __str_range_rfind_not_of(b, sub_e, str_view_it_begin(other), str_view_it_end(other));
  return (hit != sub_e) ? as_usize(it_distance(b, hit)) : str_view_npos;
}

#endif /*<< search */

#if USE_VI_LIB_IMPLEMENTATION_EMBEDDED_TESTS
#include "../__implementation/embedded_test.h"

declare_implementation_embedded_test(str_view_basics)
{
  /* `make_str_view*` & `str_view_init*` */
  str_view_t sv_empty = {0};
  expect_true(str_view_empty(&sv_empty));
  expect_eq(str_view_size(&sv_empty),   0u);
  expect_eq(str_view_length(&sv_empty), 0u);

  str_view_t sv = make_str_view("hello world");
  expect_false(str_view_empty(&sv));
  expect_eq(str_view_size(&sv),   11u);
  expect_eq(str_view_length(&sv), 11u);
  expect_eq(str_view_first(&sv),  'h');
  expect_eq(str_view_last(&sv),   'd');
  expect_eq(str_view_at(&sv, 6),  'w');

  str_view_t sv_exp = make_str_view_n("abcdef", 3);
  expect_true(str_view_equal(&sv_exp, "abc"));

  str_view_t sv_ch = make_str_view_char('X');
  expect_eq(str_view_size(&sv_ch),  1u);
  expect_eq(str_view_first(&sv_ch), 'X');

  /* `str_view_assign*`, `str_view_*sub`, `str_view_*clip` */
  str_view_t sub = str_view_sub(&sv, 6, 5);
  expect_true(str_view_equal(&sub, "world"));

  str_view_t lsub = str_view_lsub(&sv, 5);
  expect_true(str_view_equal(&lsub, "hello"));

  str_view_t rsub = str_view_rsub(&sv, 5);
  expect_true(str_view_equal(&rsub, "world"));

  str_view_lclip(&sub, 1);
  str_view_rclip(&sub, 1);
  expect_true(str_view_equal(&sub, "orl"));

  str_view_assign(&sub, "  trim_me  ");
  str_view_lclip_while(&sub, pch, *pch == ' ');
  str_view_rclip_while(&sub, pch, *pch == ' ');
  expect_true(str_view_equal(&sub, "trim_me"));

  /* `str_view_for_each`, `str_view_idx_each`, `str_view_to_str` & `str_view_pr_*` */
  char        collected[8] = {0};
  usize       idx;
  char const *it;
  str_view_idx_each(idx, it, &sub) {
    collected[idx] = *it;
  }
  expect_true(str_equal(collected, "trim_me"));

  char *owned = str_view_to_str(&sub);
  assert_ne(owned, nullptr);
  expect_true(str_equal(owned, "trim_me"));
  mem_free(owned);

  char fmt_buf[16] = {0};
  snprintf(fmt_buf, size_of(fmt_buf), str_view_pr_fmt, str_view_pr_arg(&sub));
  expect_true(str_equal(fmt_buf, "trim_me"));
}

declare_implementation_embedded_test(str_view_comparison_and_affixes)
{
  str_view_t a      = make_str_view("abc");
  str_view_t b      = make_str_view("abd");
  str_view_t ab     = make_str_view("ab");
  str_view_t a_copy = make_str_view_n("abcdef", 3);

  /* `str_view_compare*` & `str_view_equal*` */
  expect_eq(str_view_compare(&a, "abc"), 0);
  expect_eq(str_view_compare_other(&a,  &a_copy), 0);
  expect_lt(str_view_compare_other(&a,  &b),      0);
  expect_gt(str_view_compare_other(&b,  &a),      0);
  expect_lt(str_view_compare_other(&ab, &a),      0);
  expect_gt(str_view_compare_other(&a,  &ab),     0);

  expect_true(str_view_equal(&a, "abc"));
  expect_true(str_view_equal_other(&a, &a_copy));
  expect_false(str_view_equal(&a, "abcd"));
  expect_false(str_view_equal_other(&a, &b));

  /* `str_view_has_prefix*` & `str_view_has_suffix*` */
  str_view_t sv    = make_str_view("vi-lib/string/view.h");
  str_view_t pfx   = make_str_view("vi-lib/");
  str_view_t sfx   = make_str_view("view.h");
  str_view_t empty = {0};

  expect_true(str_view_has_prefix(&sv, "vi-lib/"));
  expect_true(str_view_has_prefix_other(&sv, &pfx));
  expect_true(str_view_has_prefix_char(&sv, 'v'));
  expect_false(str_view_has_prefix(&sv, "string/"));
  expect_false(str_view_has_prefix_char(&sv, 'x'));
  expect_false(str_view_has_prefix_char(&empty, 'v'));
  expect_true(str_view_has_prefix(&empty, ""));

  expect_true(str_view_has_suffix(&sv, "view.h"));
  expect_true(str_view_has_suffix_other(&sv, &sfx));
  expect_true(str_view_has_suffix_char(&sv, 'h'));
  expect_false(str_view_has_suffix(&sv, "dynamic.h"));
  expect_false(str_view_has_suffix_char(&sv, 'x'));
  expect_false(str_view_has_suffix_char(&empty, 'h'));
  expect_true(str_view_has_suffix(&empty, ""));

  /* `str_view_ltrim`, `str_view_rtrim`, `str_view_trim` */
  str_view_t ws = make_str_view(" \t\n  hello world \r\n ");
  str_view_ltrim(&ws);
  expect_true(str_view_equal(&ws, "hello world \r\n "));
  str_view_rtrim(&ws);
  expect_true(str_view_equal(&ws, "hello world"));

  str_view_t ws2 = make_str_view("\t  padded  \n");
  str_view_trim(&ws2);
  expect_true(str_view_equal(&ws2, "padded"));

  str_view_t all_ws = make_str_view(" \t\r\n ");
  str_view_trim(&all_ws);
  expect_true(str_view_empty(&all_ws));
}

declare_implementation_embedded_test(str_view_search)
{
  str_view_t sv    = make_str_view("abracadabra");
  str_view_t empty = {0};

  /* `str_view_find` & `str_view_find_at` */
  expect_eq(str_view_find(&sv,    'r'),     2u);
  expect_eq(str_view_find(&sv,    'z'),     str_view_npos);
  expect_eq(str_view_find_at(&sv, 'a', 1),  3u);
  expect_eq(str_view_find_at(&sv, 'a', 11), str_view_npos);
  expect_eq(str_view_find(&empty, 'a'),     str_view_npos);

  /* `str_view_rfind` & `str_view_rfind_at` */
  expect_eq(str_view_rfind(&sv,    'a'),    10u);
  expect_eq(str_view_rfind(&sv,    'z'),    str_view_npos);
  expect_eq(str_view_rfind_at(&sv, 'a', 5), 5u);
  expect_eq(str_view_rfind_at(&sv, 'r', 1), str_view_npos);
  expect_eq(str_view_rfind(&empty, 'a'),    str_view_npos);

  /* `str_view_find_sub*` */
  str_view_t sub = make_str_view("bra");
  expect_eq(str_view_find_sub(&sv,           "bra"),      1u);
  expect_eq(str_view_find_sub_other(&sv,     &sub),       1u);
  expect_eq(str_view_find_sub_at(&sv,        "bra", 2),   8u);
  expect_eq(str_view_find_sub_other_at(&sv,  &sub,  9),   str_view_npos);
  expect_eq(str_view_find_sub_at(&sv,        "",    4),   4u);
  expect_eq(str_view_find_sub_at(&sv,        "",    12),  str_view_npos);
  expect_eq(str_view_find_sub(&sv,           "xyz"),      str_view_npos);

  /* `str_view_rfind_sub*` */
  expect_eq(str_view_rfind_sub(&sv,          "bra"),      8u);
  expect_eq(str_view_rfind_sub_other(&sv,    &sub),       8u);
  expect_eq(str_view_rfind_sub_at(&sv,       "bra", 7),   1u);
  expect_eq(str_view_rfind_sub_other_at(&sv, &sub,  0),   str_view_npos);
  expect_eq(str_view_rfind_sub_at(&sv,       "",    5),   5u);
  expect_eq(str_view_rfind_sub(&sv,          "xyz"),      str_view_npos);

  /* `str_view_find_any_of*` & `str_view_rfind_any_of*` */
  str_view_t set = make_str_view("cd");
  expect_eq(str_view_find_any_of(&sv,        "cd"),       4u);
  expect_eq(str_view_find_any_of_other(&sv,  &set),       4u);
  expect_eq(str_view_find_any_of_at(&sv,     "cd", 5),    6u);
  expect_eq(str_view_find_any_of(&sv,        "xy"),       str_view_npos);
  expect_eq(str_view_find_any_of(&sv,        ""),         str_view_npos);

  expect_eq(str_view_rfind_any_of(&sv,       "cd"),       6u);
  expect_eq(str_view_rfind_any_of_other(&sv, &set),       6u);
  expect_eq(str_view_rfind_any_of_at(&sv,    "cd", 5),    4u);
  expect_eq(str_view_rfind_any_of(&sv,       "xy"),       str_view_npos);
  expect_eq(str_view_rfind_any_of(&sv,       ""),         str_view_npos);

  /* `str_view_find_not_of*` & `str_view_rfind_not_of*` */
  str_view_t rej = make_str_view("abr");
  expect_eq(str_view_find_not_of(&sv,        "abr"),      4u);
  expect_eq(str_view_find_not_of_other(&sv,  &rej),       4u);
  expect_eq(str_view_find_not_of_at(&sv,     "abr", 5),   6u);
  expect_eq(str_view_find_not_of_at(&sv,     "",    3),   3u);
  expect_eq(str_view_find_not_of(&sv,        "abrcd"),    str_view_npos);

  expect_eq(str_view_rfind_not_of(&sv,       "abr"),      6u);
  expect_eq(str_view_rfind_not_of_other(&sv, &rej),       6u);
  expect_eq(str_view_rfind_not_of_at(&sv,    "abr", 5),   4u);
  expect_eq(str_view_rfind_not_of_at(&sv,    "",    5),   5u);
  expect_eq(str_view_rfind_not_of(&sv,       "abrcd"),    str_view_npos);
}

#endif // USE_VI_LIB_IMPLEMENTATION_EMBEDDED_TESTS
#endif // USE_VI_LIB_IMPLEMENTATION
#endif // __VI_STRING__VIEW_H
