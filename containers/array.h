// Copyright (c) 2026 vacuum-infinitum
// SPDX-License-Identifier: MIT
//
// Type-safe C17 dynamic array inspired by C++'s `std::vector`.
//
// Features:
//  - Supports anonymous `array(T)` for local variables and named `struct_array(Tag, T)`
//    for function parameters, return types, and struct fields.
//  - Power-of-2 capacity growth via overflow-checked `mem_alloc_n()`, avoiding double
//    copies on reallocation by splitting front/inserted/tail regions directly.
//  - Compile-time type compatibility checks on insertion (`array_insert`, `array_push_*`,
//    `array_emplace_*`) and bounds-checked element/iterator access (`array_at`, `array_it_*`).
//  - Optional custom element destruction (`array_clear_custom`, `array_dtor_custom`).
//
// Example:
//  struct entry {
//    i32   id;
//    char *name;
//  };
//
//  typedef struct_array(entry_array, struct entry) entry_array_t;
//
//  static void entry_dtor(struct entry *e) { mem_free(e->name); }
//
//  entry_array_t entries;
//  array_ctor(&entries);
//
//  // 1. Construct elements in-place at back and front
//  array_emplace_back (&entries, .id = 1, .name = strfmt("alpha"));
//  array_emplace_back (&entries, .id = 2, .name = strfmt("beta"));
//  array_emplace_front(&entries, .id = 0, .name = strfmt("init"));
//
//  // 2. Insert a batch of elements at index 2
//  struct entry batch[] = {
//    { .id = 10, .name = strfmt("mid-a") },
//    { .id = 11, .name = strfmt("mid-b") },
//  };
//  array_insert(&entries, 2, batch, count_of(batch));
//
//  // 3. Iterate by pointer or by index + pointer
//  struct entry *it;
//  array_for_each(it, &entries)
//    pr_outln("entry #%d: %s", it->id, it->name);
//
//  usize idx;
//  array_idx_each(idx, it, &entries)
//    pr_outln("[%zu] %s", idx, it->name);
//
//  // 4. Destroy all elements and release backing buffer
//  array_dtor_custom(&entries, entry_dtor);

#ifndef __VI_CONTAINERS__ARRAY_H
#define __VI_CONTAINERS__ARRAY_H

#include "../compiler.h"
#include "../memory.h"

#if 1  /*>> internals `__*(...)` */

#define __struct_array(Tag, T) \
  struct Tag {                 \
    T     *__m_array_data;     \
    usize  __m_array_size;     \
    usize  __m_array_capacity; \
  }

#define __array(T) \
  __struct_array(, T)

#define __array_npos              __npos
#define __array_data(arr)         (arr)->__m_array_data
#define __array_size(arr)         (arr)->__m_array_size
#define __array_capacity(arr)     (arr)->__m_array_capacity
#define __array_entry_at(arr, i)  __array_data(arr)[i]
#define __array_entry_type(arr)   type_of(__array_entry_at(arr, 0))
#define __array_entry_size(arr)   size_of(__array_entry_at(arr, 0))
#define __array_entry_dtor(arr)   dtor_fn_type(__array_entry_type(arr))
#define __array_bytesize(arr)     (__array_size(arr) * __array_entry_size(arr))

#define __array_it_at(arr, i)     (__array_data(arr) ? &__array_entry_at(arr, i) : nullptr)
#define __array_it_begin(arr)     __array_it_at(arr, 0)
#define __array_it_end(arr)       __array_it_at(arr, __array_size(arr))
#define __array_it_penult(arr)    __array_it_at(arr, __array_size(arr) - 1)
#define __array_it_index(arr, it) as_usize((it) - __array_it_begin(arr))

typedef __array(void)             __opaque_array_t;
#define __as_opaque_array(arr)    as(__opaque_array_t *, arr)

typedef struct {
  __opaque_array_t *array;
  usize             entry_size;
} __array_info_t;

#define __array_info(arr)        \
  make_v(__array_info_t,         \
         __as_opaque_array(arr), \
         __array_entry_size(arr))

__nodiscard i32
__array_ctor(__array_info_t info, usize capacity);

void
__array_clear(__array_info_t info, opaque_dtor_fn entry_dtor);

void
__array_dtor(__array_info_t info, opaque_dtor_fn entry_dtor);

__nodiscard i32
__array_insert(__array_info_t info, usize ins_pos,
               void const *ins_data, usize ins_size);

#endif /*<< internals `__*(...)` */
#if 1  /*>> single-evaluation internals `_*(...)` */

#define _array_bytesize(__arr, arr) \
({                                  \
  __auto __arr = (arr);             \
  __array_bytesize(__arr);          \
})

#define _array_at(__arr, __i, arr, i) \
(*({                                  \
  __auto __arr = (arr);               \
  usize  __i   = (i);                 \
  assert(__i < __array_size(__arr));  \
  __array_it_at(__arr, __i);          \
}))

#define _array_last(__arr, arr)         \
({                                      \
  __auto __arr = (arr);                 \
  assert(__array_size(__arr) > 0);      \
  __array_entry_at(__arr,               \
    __array_size(__arr) - 1);           \
})

#define _array_it_at(__arr, __i, arr, i) \
({                                       \
  __auto __arr = (arr);                  \
  usize  __i   = (i);                    \
  assert(__i <= __array_size(__arr));    \
  __array_it_at(__arr, __i);             \
})

#define _array_it_end(__arr, arr) \
  _array_it_at(__arr, UNISYM, arr, __array_size(__arr))

#define _array_it_penult(__arr, arr)    \
({                                      \
  __auto __arr = (arr);                 \
  assert(__array_size(__arr) > 0);      \
  (__array_size(__arr) > 0)             \
    ? __array_it_penult(__arr)          \
    : nullptr;                          \
})

#define _array_it_index(__arr, __it, arr, it)     \
({                                                \
  __auto                           __arr = (arr); \
  __array_entry_type(__arr) const *__it  = (it);  \
  assert(__it >= __array_it_begin(__arr));        \
  (__it < __array_it_end(__arr))                  \
    ? __array_it_index(__arr, __it)               \
    : __array_npos;                               \
})

#define _array_clear_custom(__arr, __entry_dtor, arr, entry_dtor)      \
({                                                                     \
  __auto                    __arr        = (arr);                      \
  __array_entry_dtor(__arr) __entry_dtor = (entry_dtor);               \
  __array_clear(__array_info(__arr), as_opaque_dtor_fn(__entry_dtor)); \
})

#define _array_dtor_custom(__arr, __entry_dtor, arr, entry_dtor)      \
({                                                                    \
  __auto                    __arr        = (arr);                     \
  __array_entry_dtor(__arr) __entry_dtor = (entry_dtor);              \
  __array_dtor(__array_info(__arr), as_opaque_dtor_fn(__entry_dtor)); \
})

#define _array_insert(__arr, __ins_pos, __ins_data, __ins_size, \
                      arr, ins_pos, ins_data, ins_size)         \
({                                                              \
  __auto                  __arr      = (arr);                   \
  usize                   __ins_pos  = (ins_pos);               \
  decay_type_of(ins_data) __ins_data = (ins_data);              \
  usize                   __ins_size = (ins_size);              \
  static_assert(compatible_types(__array_entry_type(__arr),     \
                                 type_of(*__ins_data)),         \
                "type mismatch in array_insert()");             \
  __array_insert(__array_info(__arr), __ins_pos,                \
                 __ins_data, __ins_size);                       \
})

#define _array_push_back(__arr, arr, entry)            \
({                                                     \
  __auto __arr = (arr);                                \
  _array_insert(UNISYM, UNISYM, UNISYM, UNISYM,        \
                __arr, __array_size(__arr), entry, 1); \
})

#define _array_emplace_back(__arr, __entry, arr, init_list...)   \
({                                                               \
  __auto __arr   = (arr);                                        \
  __auto __entry = make_v(__array_entry_type(__arr), init_list); \
  (0 == __array_insert(__array_info(__arr), __array_size(__arr), \
                       &__entry, 1))                             \
    ? __array_it_penult(__arr)                                   \
    : nullptr;                                                   \
})

#define _array_emplace_front(__arr, __entry, arr, init_list...)  \
({                                                               \
  __auto __arr   = (arr);                                        \
  __auto __entry = make_v(__array_entry_type(__arr), init_list); \
  (0 == __array_insert(__array_info(__arr), 0,                   \
                       &__entry, 1))                             \
    ? __array_it_begin(__arr)                                    \
    : nullptr;                                                   \
})

#endif /*<< single-evaluation internals `_*(...)` */
#if 1  /*>> public `array_*(...)` */

#define struct_array(Tag, T)                           __struct_array(Tag, T)
#define array(T)                                       __array(T)

#define array_npos                                     __array_npos
#define array_data(arr)                                __array_data(arr)
#define array_size(arr)                                __array_size(arr)
#define array_capacity(arr)                            __array_capacity(arr)
#define array_empty(arr)                               (__array_size(arr) == 0)
#define array_bytesize(arr)                            _array_bytesize(UNISYM, arr)

#define array_at(arr, i)                               _array_at(UNISYM, UNISYM, arr, i)
#define array_first(arr)                               array_at(arr, 0)
#define array_last(arr)                                _array_last(UNISYM, arr)

#define array_it_at(arr, i)                            _array_it_at(UNISYM, UNISYM, arr, i)
#define array_it_begin(arr)                            array_it_at(arr, 0)
#define array_it_end(arr)                              _array_it_end(UNISYM, arr)
#define array_it_penult(arr)                           _array_it_penult(UNISYM, arr)
#define array_it_index(arr, it)                        _array_it_index(UNISYM, UNISYM, arr, it)

#define array_ctor_capped(arr, capacity)               __array_ctor(__array_info(arr), capacity)
#define array_ctor(arr)                                array_ctor_capped(arr, 0)

#define array_dtor_custom(arr, entry_dtor)             _array_dtor_custom(UNISYM, UNISYM, arr, entry_dtor)
#define array_dtor(arr)                                array_dtor_custom(arr, nullptr)

#define array_clear_custom(arr, entry_dtor)            _array_clear_custom(UNISYM, UNISYM, arr, entry_dtor)
#define array_clear(arr)                               array_clear_custom(arr, nullptr)

#define array_insert(arr, ins_pos, ins_data, ins_size) _array_insert(UNISYM, UNISYM, UNISYM, UNISYM, arr, ins_pos, ins_data, ins_size)
#define array_push_back(arr, entry)                    _array_push_back(UNISYM, arr, entry)
#define array_push_front(arr, entry)                   array_insert(arr, 0, entry, 1)

#define array_emplace_back(arr, init_list...)          _array_emplace_back(UNISYM, UNISYM, arr, init_list)
#define array_emplace_front(arr, init_list...)         _array_emplace_front(UNISYM, UNISYM, arr, init_list)

#define array_for_each(entry, arr)    \
  for ((entry) = array_it_begin(arr); \
       (entry) < array_it_end(arr);   \
       (entry)++)

#define array_idx_each(index, entry, arr) \
  for ((index) = 0,                       \
       (entry) = array_it_begin(arr);     \
       (index) < array_size(arr);         \
       (index)++,                         \
       (entry)++)

#endif /*<< public `array_*(...)` */

#include "../__implementation/config.h"
#if USE_VI_LIB_IMPLEMENTATION
#include <errno.h>

i32
__array_ctor(__array_info_t info, usize capacity)
{
  __opaque_array_t *arr = info.array;

  assert(info.array);
  assert(info.entry_size);

  mem_zero(arr);
  if (!capacity)
    return 0;

  array_data(arr) = mem_alloc_n(capacity, info.entry_size);
  if (!array_data(arr))
    return -errno;

  array_capacity(arr) = capacity;
  return 0;
}

void
__array_clear(__array_info_t info, opaque_dtor_fn entry_dtor)
{
  __opaque_array_t *arr = info.array;

  assert(info.array);
  assert(info.entry_size);

  if (entry_dtor && array_size(arr) && array_data(arr))
    for (usize i = 0; i < array_size(arr); ++i)
      entry_dtor(&as_bytes(array_data(arr))[info.entry_size * i]);

  array_size(arr) = 0;
}

void
__array_dtor(__array_info_t info, opaque_dtor_fn entry_dtor)
{
  assert(info.array);
  assert(info.entry_size);

  __array_clear(info, entry_dtor);
  mem_free(array_data(info.array));
  mem_zero(info.array);
}

i32
__array_insert(__array_info_t info, usize ins_pos,
               void const *ins_data, usize ins_size)
{
  __opaque_array_t  *arr      = info.array;
  type_of(mem_move) *shift_op = mem_move;
  usize              new_size, new_capacity;
  void              *dst_data;
  i32                rc;

  assert(info.array);
  assert(info.entry_size);
  assert(ins_data || ins_size == 0);

  if (unlikely(ins_size == 0))
    return 0;

  rc = compute_growth_pow2(info.entry_size,
                           array_size(arr), array_capacity(arr),
                           ins_size, &new_size, &new_capacity);
  if (rc < 0)
    return rc;

  if (rc > 0) {
    dst_data = mem_alloc_n(new_capacity, info.entry_size);
    if (!dst_data)
      return -errno;

    shift_op = mem_copy;
  } else {
    dst_data = array_data(arr);
  }

  ins_pos = min(ins_pos, array_size(arr));

  /* shift overlapping entries */
  if (ins_pos < array_size(arr)) {
    shift_op(&as_bytes(dst_data)        [info.entry_size * (ins_pos + ins_size)],
             &as_bytes(array_data(arr)) [info.entry_size * (ins_pos)],
                                         info.entry_size * (array_size(arr) - ins_pos));
  }

  /* copy new entries */
  mem_copy(&as_bytes(dst_data) [info.entry_size * (ins_pos)],
           &as_bytes(ins_data) [info.entry_size * (0)],
                                info.entry_size * (ins_size));

  if (dst_data != array_data(arr)) {
    /* copy old entries in the front on reallocation */
    if (ins_pos > 0) {
      mem_copy(&as_bytes(dst_data)        [info.entry_size * (0)],
               &as_bytes(array_data(arr)) [info.entry_size * (0)],
                                           info.entry_size * (ins_pos));
    }

    mem_free(array_data(arr));
    array_data(arr)     = dst_data;
    array_capacity(arr) = new_capacity;
  }

  array_size(arr) = new_size;
  return 0;
}

#endif // USE_VI_LIB_IMPLEMENTATION
#endif // __VI_CONTAINERS__ARRAY_H
