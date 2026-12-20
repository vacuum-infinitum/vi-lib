// Copyright (c) 2026 vacuum-infinitum
// SPDX-License-Identifier: MIT

#ifndef __VI_CONTAINERS__STRING_VIEW_H
#define __VI_CONTAINERS__STRING_VIEW_H

#include "span.h"
#include "../string.h"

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
#define sv_init(str)                      span_init(str, xstrlen(str))
#define sv_init_empty()                   span_init_empty()
#define sv_init_range(begin, end)         span_init_range(begin, end)
#define sv_init_other(other)              span_init_other(other)

#define emplace_sv_explicit(str, len)     emplace_span_v(struct string_view, str, len)
#define emplace_sv(str)                   emplace_span_v(struct string_view, str, xstrlen(str))
#define emplace_sv_empty()                emplace_span_empty_v(struct string_view)
#define emplace_sv_range(begin, end)      emplace_span_range_v(struct string_view, begin, end)
#define emplace_sv_other(other)           emplace_span_other_v(struct string_view, other)
#define emplace_sv_char(ch)               emplace_sv_explicit(char2s(ch), 1)

#define sv_assign_explicit(sv, str, len)  span_assign(sv, str, len)
#define sv_assign(sv, str)                span_assign(sv, str, xstrlen(str))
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

#define sv_for_each(ch, sv)        \
  for ((ch) = __span_it_begin(sv); \
       (ch) < __span_it_end(sv);   \
       (ch)++)

#define sv_idx_each(index, ch, sv)        \
  for ((index) = 0,                       \
       (ch)    = __span_it_at(sv, index); \
       (index) < __span_size(sv);         \
       (index)++,                         \
       (ch)    = __span_it_at(sv, index))

#define sv_pr_fmt     "%.*s"
#define sv_pr_arg(sv) (int)(sv_size(sv)), sv_data(sv)

static inline char *
sv_to_cstr(struct string_view sv)
{
  char *str;

  str = malloc(sv_size(&sv) + 1);
  if (!str)
    return nullptr;

  memcpy(str, sv_data(&sv), sv_size(&sv));
  str[sv_size(&sv)] = '\0';

  return str;
}

static inline int
__sv_compare(struct string_view sv1, struct string_view sv2)
{
  return str_alg_compare(sv_it_begin(&sv1), sv_it_end(&sv1),
                         sv_it_begin(&sv2), sv_it_end(&sv2));
}

static inline int
__sv_sub_compare(struct string_view sv1, size_t p1, size_t n1,
                 struct string_view sv2)
{
  return __sv_compare(sv_sub(&sv1, p1, n1), sv2);
}

static inline int
__sv_sub_compare_sub(struct string_view sv1, size_t p1, size_t n1,
                     struct string_view sv2, size_t p2, size_t n2)
{
  return __sv_compare(sv_sub(&sv1, p1, n1),
                      sv_sub(&sv2, p2, n2));
}

static inline size_t
__sv_find(struct string_view sv1, struct string_view sv2, size_t p1)
{
  char const *it1;

  if (sv_size(&sv2) == 0
   || sv_size(&sv1) <= p1)
    return sv_npos;

  it1 = str_alg_find(sv_it_at(&sv1, p1), sv_it_end(&sv1),
                     sv_it_begin(&sv2),  sv_it_end(&sv2));
  return sv_it_index(&sv1, it1);
}

static inline size_t
__sv_rfind(struct string_view sv1, struct string_view sv2, size_t p1)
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

static inline size_t
__sv_find_any_of(struct string_view sv1, struct string_view sv2, size_t p1)
{
  char const *it1;

  if (sv_size(&sv2) == 0
   || sv_size(&sv1) <= p1)
    return sv_npos;

  it1 = str_alg_find_any_of(sv_it_at(&sv1, p1), sv_it_end(&sv1),
                            sv_it_begin(&sv2),  sv_it_end(&sv2));
  return sv_it_index(&sv1, it1);
}

static inline size_t
__sv_rfind_any_of(struct string_view sv1, struct string_view sv2, size_t p1)
{
  char const *it1;

  if (sv_size(&sv2) == 0)
    return sv_npos;

  p1 = p1 < sv_size(&sv1) ? p1 + 1 : sv_size(&sv1);
  it1 = str_alg_rfind_any_of(sv_it_begin(&sv1), sv_it_at(&sv1, p1),
                             sv_it_begin(&sv2), sv_it_end(&sv2));
  return sv_it_index(&sv1, it1);
}

static inline size_t
__sv_find_not_of(struct string_view sv1, struct string_view sv2, size_t p1)
{
  char const *it1;

  if (sv_size(&sv2) == 0
   || sv_size(&sv1) <= p1)
    return sv_npos;

  it1 = str_alg_find_not_of(sv_it_at(&sv1, p1), sv_it_end(&sv1),
                            sv_it_begin(&sv2),  sv_it_end(&sv2));
  return sv_it_index(&sv1, it1);
}

static inline size_t
__sv_rfind_not_of(struct string_view sv1, struct string_view sv2, size_t p1)
{
  char const *it1;

  if (sv_size(&sv2) == 0)
    return sv_npos;

  p1  = p1 < sv_size(&sv1) ? p1 + 1 : sv_size(&sv1);
  it1 = str_alg_rfind_not_of(sv_it_begin(&sv1), sv_it_at(&sv1, p1),
                             sv_it_begin(&sv2), sv_it_end(&sv2));
  return sv_it_index(&sv1, it1);
}

static inline bool
__sv_has_prefix(struct string_view sv, struct string_view pfx)
{
  return (sv_size(&sv) >= sv_size(&pfx))
      && (__sv_sub_compare(sv, 0, sv_size(&pfx), pfx) == 0);
}

static inline bool
__sv_has_suffix(struct string_view sv, struct string_view sfx)
{
  return (sv_size(&sv) >= sv_size(&sfx))
      && (__sv_sub_compare(sv, sv_size(&sv) - sv_size(&sfx), sv_npos, sfx) == 0);
}

static inline void
sv_ltrim(struct string_view *sv)
{
  sv_lclip_while(sv, pch, isspace(*pch));
}

static inline void
sv_rtrim(struct string_view *sv)
{
  sv_rclip_while(sv, pch, isspace(*pch));
}

static inline void
sv_trim(struct string_view *sv)
{
  sv_ltrim(sv);
  sv_rtrim(sv);
}

#define sv_compare(sv, str)                            __sv_compare(*(sv), emplace_sv(str))
#define sv_compare_other(sv, other)                    __sv_compare(*(sv), *(other))
#define sv_is_equal(sv, str)                           (sv_compare(sv, str)         == 0)
#define sv_is_equal_other(sv, other)                   (sv_compare_other(sv, other) == 0)

#define sv_find_at(sv, str, pos)                       __sv_find(*(sv), emplace_sv(str), pos)
#define sv_find_char_at(sv, ch, pos)                   __sv_find(*(sv), emplace_sv_char(ch), pos)
#define sv_find_other_at(sv, other, pos)               __sv_find(*(sv), *(other), pos)
#define sv_find(sv, str)                               sv_find_at(sv, str, 0)
#define sv_find_char(sv, ch)                           sv_find_char_at(sv, ch, 0)
#define sv_find_other(sv, other)                       sv_find_other_at(sv, other, 0)

#define sv_rfind_at(sv, str, pos)                      __sv_rfind(*(sv), emplace_sv(str), pos)
#define sv_rfind_char_at(sv, ch, pos)                  __sv_rfind(*(sv), emplace_sv_char(ch), pos)
#define sv_rfind_other_at(sv, other, pos)              __sv_rfind(*(sv), *(other), pos)
#define sv_rfind(sv, str)                              sv_rfind_at(sv, str, sv_npos)
#define sv_rfind_char(sv, ch)                          sv_rfind_char_at(sv, ch, sv_npos)
#define sv_rfind_other(sv, other)                      sv_rfind_other_at(sv, other, sv_npos)

#define sv_find_any_of_at(sv, str, pos)                __sv_find_any_of(*(sv), emplace_sv(str), pos)
#define sv_find_any_of_other_at(sv, other, pos)        __sv_find_any_of(*(sv), *(other), pos)
#define sv_find_any_of(sv, str)                        sv_find_any_of_at(sv, str, 0)
#define sv_find_any_of_other(sv, other)                sv_find_any_of_other_at(sv, other, 0)

#define sv_rfind_any_of_at(sv, str, pos)               __sv_rfind_any_of(*(sv), emplace_sv(str), pos)
#define sv_rfind_any_of_other_at(sv, other, pos)       __sv_rfind_any_of(*(sv), *(other), pos)
#define sv_rfind_any_of(sv, str)                       sv_rfind_any_of_at(sv, str, sv_npos)
#define sv_rfind_any_of_other(sv, other)               sv_rfind_any_of_other_at(sv, other, sv_npos)

#define sv_find_not_of_at(sv, str, pos)                __sv_find_not_of(*(sv), emplace_sv(str), pos)
#define sv_find_not_of_other_at(sv, other, pos)        __sv_find_not_of(*(sv), *(other), pos)
#define sv_find_not_of(sv, str)                        sv_find_not_of_at(sv, str, 0)
#define sv_find_not_of_other(sv, other)                sv_find_not_of_other_at(sv, other, 0)

#define sv_rfind_not_of_at(sv, str, pos)               __sv_rfind_not_of(*(sv), emplace_sv(str), pos)
#define sv_rfind_not_of_other_at(sv, other, pos)       __sv_rfind_not_of(*(sv), *(other), pos)
#define sv_rfind_not_of(sv, str)                       sv_rfind_not_of_at(sv, str, sv_npos)
#define sv_rfind_not_of_other(sv, other)               sv_rfind_not_of_other_at(sv, other, sv_npos)

#define sv_has_prefix(sv, str)                         __sv_has_prefix(*(sv), emplace_sv(str))
#define sv_has_prefix_char(sv, ch)                     __sv_has_prefix(*(sv), emplace_sv_char(ch))
#define sv_has_prefix_other(sv, other)                 __sv_has_prefix(*(sv), *(other))

#define sv_has_suffix(sv, str)                         __sv_has_suffix(*(sv), emplace_sv(str))
#define sv_has_suffix_char(sv, ch)                     __sv_has_suffix(*(sv), emplace_sv_char(ch))
#define sv_has_suffix_other(sv, other)                 __sv_has_suffix(*(sv), *(other))

#endif // __VI_CONTAINERS__STRING_VIEW_H
