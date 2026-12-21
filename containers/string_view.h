// Copyright (c) 2026 vacuum-infinitum
// SPDX-License-Identifier: MIT
//
// Non-owning read-only view over a character sequence (`struct_span(string_view, char const)`),
// inspired by C++'s `std::string_view`.
//
// Features:
//  - Built directly on `span(char const)` - inherits zero-copy slicing (`sv_sub`, `sv_lsub`,
//    `sv_rsub`), clipping (`sv_lclip*`, `sv_rclip*`), and bounds-checked accessors.
//  - Compile-time length deduction for string literals (`make_sv("...")`) alongside explicit
//    length (`make_sv_explicit`) and pointer-range (`make_sv_range`) constructors.
//  - Search (`sv_find*`, `sv_rfind*`, `sv_find_any_of*`, `sv_find_not_of*`), prefix/suffix
//    checks (`sv_has_prefix*`, `sv_has_suffix*`), whitespace trimming (`sv_trim`), and
//    `printf` formatting (`sv_pr_fmt`, `sv_pr_arg`).
//
// Example:
//  struct string_view line = make_sv("  key = value  ");
//  sv_trim(&line);
//
//  usize eq_pos = sv_find_char(&line, '=');
//  if (eq_pos != sv_npos) {
//    struct string_view key = sv_lsub(&line, eq_pos);
//    struct string_view val = sv_sub(&line, eq_pos + 1, sv_npos);
//    sv_trim(&key);
//    sv_trim(&val);
//    pr_outln(sv_pr_fmt " -> " sv_pr_fmt, sv_pr_arg(&key), sv_pr_arg(&val));
//  }
//
//  if (sv_has_prefix(&line, "key")) {
//    char *cstr = sv_to_cstr(&line); // heap-allocated null-terminated copy
//    mem_free(cstr);
//  }

#ifndef __VI_CONTAINERS__STRING_VIEW_H
#define __VI_CONTAINERS__STRING_VIEW_H

#include "span.h"
#include "../string.h"

#include <ctype.h>

struct_span(string_view, char const);

#define sv_npos                           span_npos
#define sv_data(sv)                       span_data(sv)
#define sv_size(sv)                       span_size(sv)
#define sv_empty(sv)                      span_empty(sv)

#define sv_at(sv, i)                      span_at(sv, i)
#define sv_first(sv)                      span_first(sv)
#define sv_last(sv)                       span_last(sv)

#define sv_it_at(sv, i)                   span_it_at(sv, i)
#define sv_it_begin(sv)                   span_it_begin(sv)
#define sv_it_end(sv)                     span_it_end(sv)
#define sv_it_penult(sv)                  span_it_penult(sv)
#define sv_it_index(sv, it)               span_it_index(sv, it)

#define sv_init_explicit(str, len)        span_init(str, len)
#define sv_init(str)                      span_init(str, any_strlen(str))
#define sv_init_empty()                   span_init_empty()
#define sv_init_range(begin, end)         span_init_range(begin, end)
#define sv_init_other(other)              span_init_other(other)

#define make_sv_explicit(str, len)        make_span_v(struct string_view, str, len)
#define make_sv(str)                      make_span_v(struct string_view, str, any_strlen(str))
#define make_sv_empty()                   make_span_empty_v(struct string_view)
#define make_sv_range(begin, end)         make_span_range_v(struct string_view, begin, end)
#define make_sv_other(other)              make_span_other_v(struct string_view, other)
#define make_sv_char(ch)                  make_sv_explicit(char2s(ch), 1)

#define sv_assign_explicit(sv, str, len)  span_assign(sv, str, len)
#define sv_assign(sv, str)                span_assign(sv, str, any_strlen(str))
#define sv_assign_range(sv, begin, end)   span_assign_range(sv, begin, end)
#define sv_assign_other(sv, other)        span_assign_other(sv, other)

#define sv_lsub(sv, count)                span_lsub(sv, count)
#define sv_rsub(sv, count)                span_rsub(sv, count)
#define sv_sub(sv, offset, count)         span_sub(sv, offset, count)

#define sv_lclip(sv, count)               span_lclip(sv, count)
#define sv_rclip(sv, count)               span_rclip(sv, count)
#define sv_clip(sv, count)                span_clip(sv, count)

#define sv_lclip_while(sv, x_i, cond)     span_lclip_while(sv, x_i, cond)
#define sv_rclip_while(sv, x_i, cond)     span_rclip_while(sv, x_i, cond)

#define sv_for_each(ch, sv)               span_for_each(ch, sv)
#define sv_idx_each(index, ch, sv)        span_idx_each(index, ch, sv)


#define _sv_pr_arg(__sv, sv)              \
({                                        \
  __auto __sv = (sv);                     \
  assert(sv_size(__sv) <= __INT_MAX__);   \
  as_i32(sv_size(__sv));                  \
}), sv_data(sv)

#define sv_pr_fmt                         "%.*s"
#define sv_pr_arg(sv)                     _sv_pr_arg(UNISYM, sv)


__nodiscard static inline char *
sv_to_cstr(struct string_view const *sv)
{
  char *str;

  str = malloc(sv_size(sv) + 1);
  if (!str)
    return nullptr;

  if (sv_size(sv) > 0)
    mem_copy(str, sv_data(sv), sv_size(sv));
  str[sv_size(sv)] = '\0';

  return str;
}

__nodiscard static inline i32
__sv_compare(struct string_view sv1, struct string_view sv2)
{
  return str_alg_compare(sv_it_begin(&sv1), sv_it_end(&sv1),
                         sv_it_begin(&sv2), sv_it_end(&sv2));
}

__nodiscard static inline i32
__sv_sub_compare(struct string_view sv1, usize p1, usize n1,
                 struct string_view sv2)
{
  return __sv_compare(sv_sub(&sv1, p1, n1), sv2);
}

__nodiscard static inline i32
__sv_sub_compare_sub(struct string_view sv1, usize p1, usize n1,
                     struct string_view sv2, usize p2, usize n2)
{
  return __sv_compare(sv_sub(&sv1, p1, n1),
                      sv_sub(&sv2, p2, n2));
}

__nodiscard static inline usize
__sv_find(struct string_view sv1, struct string_view sv2, usize p1)
{
  char const *it1;

  if (sv_size(&sv2) == 0
   || sv_size(&sv1) <= p1)
    return sv_npos;

  it1 = str_alg_find(sv_it_at(&sv1, p1), sv_it_end(&sv1),
                     sv_it_begin(&sv2),  sv_it_end(&sv2));
  return sv_it_index(&sv1, it1);
}

__nodiscard static inline usize
__sv_rfind(struct string_view sv1, struct string_view sv2, usize p1)
{
  char const *it1;

  if (sv_size(&sv2) == 0)
    return sv_npos;

  p1 = min(p1, sv_size(&sv1));
  if (sv_size(&sv2) < sv_size(&sv1) - p1)
    p1 += sv_size(&sv2);
  else
    p1  = sv_size(&sv1);

  it1 = str_alg_rfind(sv_it_begin(&sv1), sv_it_at(&sv1, p1),
                      sv_it_begin(&sv2), sv_it_end(&sv2));
  return sv_it_index(&sv1, it1);
}

__nodiscard static inline usize
__sv_find_any_of(struct string_view sv1, struct string_view sv2, usize p1)
{
  char const *it1;

  if (sv_size(&sv2) == 0
   || sv_size(&sv1) <= p1)
    return sv_npos;

  it1 = str_alg_find_any_of(sv_it_at(&sv1, p1), sv_it_end(&sv1),
                            sv_it_begin(&sv2),  sv_it_end(&sv2));
  return sv_it_index(&sv1, it1);
}

__nodiscard static inline usize
__sv_rfind_any_of(struct string_view sv1, struct string_view sv2, usize p1)
{
  char const *it1;

  if (sv_size(&sv2) == 0)
    return sv_npos;

  p1 = p1 < sv_size(&sv1) ? p1 + 1 : sv_size(&sv1);
  it1 = str_alg_rfind_any_of(sv_it_begin(&sv1), sv_it_at(&sv1, p1),
                             sv_it_begin(&sv2), sv_it_end(&sv2));
  return sv_it_index(&sv1, it1);
}

__nodiscard static inline usize
__sv_find_not_of(struct string_view sv1, struct string_view sv2, usize p1)
{
  char const *it1;

  if (sv_size(&sv2) == 0
   || sv_size(&sv1) <= p1)
    return sv_npos;

  it1 = str_alg_find_not_of(sv_it_at(&sv1, p1), sv_it_end(&sv1),
                            sv_it_begin(&sv2),  sv_it_end(&sv2));
  return sv_it_index(&sv1, it1);
}

__nodiscard static inline usize
__sv_rfind_not_of(struct string_view sv1, struct string_view sv2, usize p1)
{
  char const *it1;

  if (sv_size(&sv2) == 0)
    return sv_npos;

  p1  = p1 < sv_size(&sv1) ? p1 + 1 : sv_size(&sv1);
  it1 = str_alg_rfind_not_of(sv_it_begin(&sv1), sv_it_at(&sv1, p1),
                             sv_it_begin(&sv2), sv_it_end(&sv2));
  return sv_it_index(&sv1, it1);
}

__nodiscard static inline bool
__sv_has_prefix(struct string_view sv, struct string_view pfx)
{
  return (sv_size(&sv) >= sv_size(&pfx))
      && (__sv_sub_compare(sv, 0, sv_size(&pfx), pfx) == 0);
}

__nodiscard static inline bool
__sv_has_suffix(struct string_view sv, struct string_view sfx)
{
  return (sv_size(&sv) >= sv_size(&sfx))
      && (__sv_sub_compare(sv, sv_size(&sv) - sv_size(&sfx), sv_npos, sfx) == 0);
}

static inline void
sv_ltrim(struct string_view *sv)
{ sv_lclip_while(sv, pch, isspace(as_u8(*pch))); }

static inline void
sv_rtrim(struct string_view *sv)
{ sv_rclip_while(sv, pch, isspace(as_u8(*pch))); }

static inline void
sv_trim(struct string_view *sv)
{
  sv_ltrim(sv);
  sv_rtrim(sv);
}

#define sv_compare(sv, str)                       __sv_compare(*(sv), make_sv(str))
#define sv_compare_other(sv, other)               __sv_compare(*(sv), *(other))
#define sv_is_equal(sv, str)                      (sv_compare(sv, str)         == 0)
#define sv_is_equal_other(sv, other)              (sv_compare_other(sv, other) == 0)

#define sv_find_at(sv, str, pos)                  __sv_find(*(sv), make_sv(str), pos)
#define sv_find_char_at(sv, ch, pos)              __sv_find(*(sv), make_sv_char(ch), pos)
#define sv_find_other_at(sv, other, pos)          __sv_find(*(sv), *(other), pos)
#define sv_find(sv, str)                          sv_find_at(sv, str, 0)
#define sv_find_char(sv, ch)                      sv_find_char_at(sv, ch, 0)
#define sv_find_other(sv, other)                  sv_find_other_at(sv, other, 0)

#define sv_rfind_at(sv, str, pos)                 __sv_rfind(*(sv), make_sv(str), pos)
#define sv_rfind_char_at(sv, ch, pos)             __sv_rfind(*(sv), make_sv_char(ch), pos)
#define sv_rfind_other_at(sv, other, pos)         __sv_rfind(*(sv), *(other), pos)
#define sv_rfind(sv, str)                         sv_rfind_at(sv, str, sv_npos)
#define sv_rfind_char(sv, ch)                     sv_rfind_char_at(sv, ch, sv_npos)
#define sv_rfind_other(sv, other)                 sv_rfind_other_at(sv, other, sv_npos)

#define sv_find_any_of_at(sv, str, pos)           __sv_find_any_of(*(sv), make_sv(str), pos)
#define sv_find_any_of_other_at(sv, other, pos)   __sv_find_any_of(*(sv), *(other), pos)
#define sv_find_any_of(sv, str)                   sv_find_any_of_at(sv, str, 0)
#define sv_find_any_of_other(sv, other)           sv_find_any_of_other_at(sv, other, 0)

#define sv_rfind_any_of_at(sv, str, pos)          __sv_rfind_any_of(*(sv), make_sv(str), pos)
#define sv_rfind_any_of_other_at(sv, other, pos)  __sv_rfind_any_of(*(sv), *(other), pos)
#define sv_rfind_any_of(sv, str)                  sv_rfind_any_of_at(sv, str, sv_npos)
#define sv_rfind_any_of_other(sv, other)          sv_rfind_any_of_other_at(sv, other, sv_npos)

#define sv_find_not_of_at(sv, str, pos)           __sv_find_not_of(*(sv), make_sv(str), pos)
#define sv_find_not_of_other_at(sv, other, pos)   __sv_find_not_of(*(sv), *(other), pos)
#define sv_find_not_of(sv, str)                   sv_find_not_of_at(sv, str, 0)
#define sv_find_not_of_other(sv, other)           sv_find_not_of_other_at(sv, other, 0)

#define sv_rfind_not_of_at(sv, str, pos)          __sv_rfind_not_of(*(sv), make_sv(str), pos)
#define sv_rfind_not_of_other_at(sv, other, pos)  __sv_rfind_not_of(*(sv), *(other), pos)
#define sv_rfind_not_of(sv, str)                  sv_rfind_not_of_at(sv, str, sv_npos)
#define sv_rfind_not_of_other(sv, other)          sv_rfind_not_of_other_at(sv, other, sv_npos)

#define sv_has_prefix(sv, str)                    __sv_has_prefix(*(sv), make_sv(str))
#define sv_has_prefix_char(sv, ch)                __sv_has_prefix(*(sv), make_sv_char(ch))
#define sv_has_prefix_other(sv, other)            __sv_has_prefix(*(sv), *(other))

#define sv_has_suffix(sv, str)                    __sv_has_suffix(*(sv), make_sv(str))
#define sv_has_suffix_char(sv, ch)                __sv_has_suffix(*(sv), make_sv_char(ch))
#define sv_has_suffix_other(sv, other)            __sv_has_suffix(*(sv), *(other))

#endif // __VI_CONTAINERS__STRING_VIEW_H
