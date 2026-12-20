// Copyright (c) 2026 vacuum-infinitum
// SPDX-License-Identifier: MIT
//
// Non-owning typed view over a contiguous sequence of objects, inspired by C++'s `std::span`.
//
// Features:
//  - Supports anonymous `span(T)` for local variables and named `struct_span(Tag, T)`
//    for function parameters, return types, and struct fields (including built-in
//    `struct u8_span` and `struct u8_const_span`).
//  - Bounds-checked element/iterator access (`span_at`, `span_it_*`), sub-span slicing
//    (`span_lsub`, `span_rsub`, `span_sub`), and in-place window clipping (`span_lclip*`,
//    `span_rclip*`, `span_clip`).
//  - Raw byte reinterpretation via `span_as_bytes` and `span_as_const_bytes`.
//
// Example:
//  typedef struct_span(i32_span, i32) i32_span_t;
//
//  i32 raw[] = { 0, 10, 20, 30, 40, 0 };
//  i32_span_t view = make_span_array_v(i32_span_t, raw);
//
//  // 1. Trim leading/trailing zeros in place
//  span_lclip_while(&view, it, *it == 0);
//  span_rclip_while(&view, it, *it == 0);
//
//  // 2. Take a non-owning sub-slice [1..3)
//  i32_span_t mid = span_sub(&view, 1, 2);
//
//  // 3. Iterate elements and inspect raw byte representation
//  i32 *val;
//  span_for_each(val, &mid)
//    pr_outln("val = %d", *val);
//
//  struct u8_const_span bytes = span_as_const_bytes(&mid);
//  pr_outln("byte size = %zu", span_bytesize(&bytes));

#ifndef __VI_CONTAINERS__SPAN_H
#define __VI_CONTAINERS__SPAN_H

#include "../compiler.h"
#include "../memory.h"

#define __span_npos __npos

#define __struct_span(Tag, T) \
  struct Tag {                \
    T     *data;              \
    usize  size;              \
  }

__struct_span(u8_const_span, u8 const);
__struct_span(u8_span,       u8);

#define __span(T) \
  __struct_span(, T)

#define __span_init(_data, _size) \
  {                               \
    .data = (_data),              \
    .size = (_size),              \
  }

#define __span_data(span)         (span)->data
#define __span_size(span)         (span)->size
#define __span_entry_at(span, i)  __span_data(span)[i]
#define __span_entry_type(span)   type_of(__span_entry_at(span, 0))
#define __span_entry_size(span)   size_of(__span_entry_at(span, 0))
#define __span_bytesize(span)     (__span_size(span) * __span_entry_size(span))

#define __span_it_at(span, i)     &__span_entry_at(span, i)
#define __span_it_type(span)      type_of(__span_it_at(span, 0))
#define __span_it_begin(span)     __span_it_at(span, 0)
#define __span_it_end(span)       __span_it_at(span, __span_size(span))
#define __span_it_penult(span)    __span_it_at(span, __span_size(span) - 1)

#define _span_it_index(__it, span, it)        \
({                                            \
  __span_entry_type(span) const *__it = (it); \
  assert(__it >= __span_it_begin(span));      \
  (__it < __span_it_end(span)                 \
    ? (usize)(__it - __span_it_begin(span))   \
    : __span_npos);                           \
})

#define _span_assert_index(__i, span, i) \
({                                       \
  usize __i = (i);                       \
  assert(__i < __span_size(span));       \
  __i;                                   \
})

#define _span_assert_it_index(__i, span, i) \
({                                          \
  usize __i = (i);                          \
  assert(__i <= __span_size(span));         \
  __i;                                      \
})

#define __span_assert_index(span, i) \
  _span_assert_index(UNISYM, span, i)

#define __span_assert_it_index(span, i) \
  _span_assert_it_index(UNISYM, span, i)

#define _span_it_at(__i, span, i)                         \
({                                                        \
  usize __i = __span_assert_it_index(span, i);            \
  __span_data(span) ? __span_it_at(span, __i) : nullptr;  \
})


#define span_npos                             __span_npos
#define struct_span(Tag, T)                   __struct_span(Tag, T)
#define span(T)                               __span(T)
#define span_data(span)                       (__span_data(span))
#define span_size(span)                       (__span_size(span))
#define span_empty(span)                      (__span_size(span) == 0)
#define span_bytesize(span)                   (__span_bytesize(span))

#define span_at(span, i)                      (__span_entry_at(span, __span_assert_index(span, i)))
#define span_first(span)                      span_at(span, 0)
#define span_last(span)                       span_at(span, __span_size(span) - 1)

#define span_it_at(span, i)                   _span_it_at(UNISYM, span, i)
#define span_it_begin(span)                   span_it_at(span, 0)
#define span_it_end(span)                     span_it_at(span, __span_size(span))
#define span_it_penult(span)                  span_it_at(span, __span_size(span) - 1)
#define span_it_index(span, it)               _span_it_index(UNISYM, span, it)

#define span_init(data, size)                 __span_init(data, size)
#define span_init_empty()                     __span_init(nullptr, 0)
#define span_init_array(array)                __span_init(array, count_of(array))
#define span_init_range(begin, end)           __span_init(begin, ((usize)((end) - (begin))))
#define span_init_other(other)                __span_init(__span_data(other), __span_size(other))

#define make_span_v(T, data, size)            (T) span_init(data, size)
#define make_span_empty_v(T)                  (T) span_init_empty()
#define make_span_array_v(T, array)           (T) span_init_array(array)
#define make_span_range_v(T, begin, end)      (T) span_init_range(begin, end)
#define make_span_other_v(T, other)           (T) span_init_other(other)

#define make_span_of(span, data, size)        (type_of(span)) span_init(data, size)
#define make_span_empty_of(span)              (type_of(span)) span_init_empty()
#define make_span_array_of(span, array)       (type_of(span)) span_init_array(array)
#define make_span_range_of(span, begin, end)  (type_of(span)) span_init_range(begin, end)
#define make_span_other_of(span, other)       (type_of(span)) span_init_other(other)

#define span_as_bytes(span)                \
  make_span_v(struct u8_span,              \
              as_bytes(__span_data(span)), \
              __span_bytesize(span))

#define span_as_const_bytes(span)                \
  make_span_v(struct u8_const_span,              \
              as_const_bytes(__span_data(span)), \
              __span_bytesize(span))


#define _span_assign(__data, __size, span, data, size)    \
({                                                        \
  decay_type_of(data) __data = (data);                    \
  usize               __size = (size);                    \
  static_assert(is_compatible_types(__span_it_type(span), \
                                    type_of(__data)),     \
                "type mismatch in span_assign()");        \
  __span_data(span) = (__data);                           \
  __span_size(span) = (__size);                           \
})

#define span_assign(span, data, size)       _span_assign(UNISYM, UNISYM, span, data, size)
#define span_assign_array(span, array)      span_assign(span, array, count_of_static_array(array))
#define span_assign_range(span, begin, end) span_assign(span, begin, ((usize)((end) - (begin))))
#define span_assign_other(span, other)      span_assign(span, __span_data(other), __span_size(other))

#define _span_lsub(__count, span, count)                         \
({                                                               \
  usize __count = (count);                                       \
  assert(__count <= __span_size(span));                          \
  make_span_v(type_of_at(span), __span_it_begin(span), __count); \
})

#define _span_rsub(__count, span, count)     \
({                                           \
  usize __count = (count);                   \
  assert(__count <= __span_size(span));      \
  make_span_v(type_of_at(span),              \
              __span_it_end(span) - __count, \
              __count);                      \
})

#define _span_sub(__offset, __count, span, offset, count) \
({                                                        \
  usize __offset = (offset);                              \
  usize __count = (count);                                \
  assert(__offset <= __span_size(span));                  \
  assert(__count == __span_npos                           \
      || __count <= __span_size(span) - __offset);        \
  make_span_v(type_of_at(span),                           \
              __span_it_begin(span) + __offset,           \
              __count == __span_npos                      \
                ? __span_size(span) - __offset            \
                : __count);                               \
})

#define span_lsub(span, count)        _span_lsub(UNISYM, span, count)
#define span_rsub(span, count)        _span_rsub(UNISYM, span, count)
#define span_sub(span, offset, count) _span_sub(UNISYM, UNISYM, span, offset, count)

#define __span_lclip(span, count) \
do {                              \
  __span_size(span) -= (count);   \
  __span_data(span) += (count);   \
} while (0)

#define __span_rclip(span, count) \
do {                              \
  __span_size(span) -= (count);   \
} while (0)

#define _span_lclip(__count, span, count) \
({                                        \
  usize __count = (count);               \
  assert(__count <= __span_size(span));   \
  __span_lclip(span, __count);            \
})

#define _span_rclip(__count, span, count) \
({                                        \
  usize __count = (count);               \
  assert(__count <= __span_size(span));   \
  __span_rclip(span, __count);            \
})

#define _span_clip(__count, span, count)    \
({                                          \
  usize __count = (count);                 \
  assert(__count * 2 <= __span_size(span)); \
  __span_lclip(span, count);                \
  __span_rclip(span, count);                \
})

#define span_lclip(span, count) _span_lclip(UNISYM, span, count)
#define span_rclip(span, count) _span_rclip(UNISYM, span, count)
#define span_clip(span, count)  _span_clip(UNISYM, span, count)

#define span_lclip_while(span, x_i, cond) \
({                                        \
  __span_it_type(span) x_i;               \
  while (__span_size(span) != 0) {        \
    x_i = __span_it_begin(span);          \
    if (!(cond))                          \
      break;                              \
    __span_lclip(span, 1);                \
  }                                       \
})

#define span_rclip_while(span, x_i, cond) \
({                                        \
  __span_it_type(span) x_i;               \
  while (__span_size(span) != 0) {        \
    x_i = __span_it_penult(span);         \
    if (!(cond))                          \
      break;                              \
    __span_rclip(span, 1);                \
  }                                       \
})

#define span_for_each(entry, span)    \
  for ((entry) = span_it_begin(span); \
       (entry) < span_it_end(span);   \
       (entry)++)

#define span_idx_each(index, entry, span) \
  for ((index) = 0,                       \
       (entry) = span_it_begin(span);     \
       (index) < span_size(span);         \
       (index)++,                         \
       (entry) = span_it_at(span, index))

#endif // __VI_CONTAINERS__SPAN_H

