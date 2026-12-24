// Copyright (c) 2026 vacuum-infinitum
// SPDX-License-Identifier: MIT

#ifndef __VI_CONTAINERS__ARRAY__FLUID_H
#define __VI_CONTAINERS__ARRAY__FLUID_H

#include "../../compiler.h"
#include "../../memory.h"

#if 1  /*==> [private] */
#if 1  /*==> ==> [type-declarator] */

#define __struct_fluid_arr(Tag, T) \
  struct Tag {                     \
    T     *__m_seq_data;           \
    usize  __m_seq_size;           \
    usize  __m_seq_capacity;       \
  }

#define __fluid_arr(T) \
  __struct_fluid_arr(, T)


/* type-erased alias used by out-of-line `__fluid_arr_*` implementation routines
   to operate on arbitrary `struct_fluid_arr(Tag, T)` instantiations without
   code bloat. marked `__may_alias` so GCC/Clang permit accessing the caller's
   typed struct fields (`T *__m_seq_data`, `__m_seq_size`, `__m_seq_capacity`)
   through `__fluid_arr_alias_t *` under `-fstrict-aliasing` (`-O2`/`-O3`)
   without dead-store elimination or miscompilation. */
typedef __struct_fluid_arr(__fluid_arr_alias, u8)
  __may_alias
  __fluid_arr_alias_t;

#endif /*<== <== [type-declarator] */
#if 1  /*==> ==> [accessors] */

#define __fluid_arr_npos              __npos
#define __fluid_arr_data(fa)          (fa)->__m_seq_data
#define __fluid_arr_size(fa)          (fa)->__m_seq_size
#define __fluid_arr_capacity(fa)      (fa)->__m_seq_capacity
#define __fluid_arr_elt_at(fa, i)     __fluid_arr_data(fa)[i]
#define __fluid_arr_elt_type(fa)      type_of(__fluid_arr_elt_at(fa, 0))
#define __fluid_arr_elt_size(fa)      size_of(__fluid_arr_elt_at(fa, 0))
#define __fluid_arr_elt_dtor(fa)      dtor_fn_type(__fluid_arr_elt_type(fa))
#define __fluid_arr_bytesize(fa)      (__fluid_arr_size(fa) * __fluid_arr_elt_size(fa))

#define __fluid_arr_it_type(fa)       __fluid_arr_elt_type(fa) *
#define __fluid_arr_cit_type(fa)      __fluid_arr_elt_type(fa) const *
#define __fluid_arr_it_at(fa, i)      (__fluid_arr_data(fa) ? &__fluid_arr_elt_at(fa, i) : nullptr)
#define __fluid_arr_it_begin(fa)      __fluid_arr_it_at(fa, 0)
#define __fluid_arr_it_end(fa)        __fluid_arr_it_at(fa, __fluid_arr_size(fa))
#define __fluid_arr_it_penult(fa)     __fluid_arr_it_at(fa, __fluid_arr_size(fa) - 1)
#define __fluid_arr_it_index(fa, it)  as_usize((it) - __fluid_arr_it_begin(fa))


#define __make_fluid_arr_elt(fa, init_list...) \
  make_v(__fluid_arr_elt_type(fa), init_list)

#define __fluid_arr_view_type(fa) \
  mem_view(__fluid_arr_elt_type(fa))

#define __make_fluid_arr_view_v(TView, fa) \
  make_mem_view_v(TView,                   \
                  __fluid_arr_data(fa),    \
                  __fluid_arr_size(fa))

#endif /*<== <== [accessors] */
#if 1  /*==> ==> [opacification] */

typedef struct {
  __fluid_arr_alias_t * const fa_alias;
  usize                 const elt_size;
} __fluid_arr_desc_t;

#define __fluid_arr_describe(fa)        \
  make_v(__fluid_arr_desc_t,            \
         as(__fluid_arr_alias_t *, fa), \
         __fluid_arr_elt_size(fa))

#endif /*<== <== [opacification] */
#if 1  /*==> ==> [lifecycle & capacity] */

__nodiscard i32
__fluid_arr_ctor_n(__fluid_arr_desc_t desc,
                   void const *init_data, usize init_size);

void
__fluid_arr_dtor(__fluid_arr_desc_t desc, opaque_dtor_fn elt_dtor);

void
__fluid_arr_clear(__fluid_arr_desc_t desc, opaque_dtor_fn elt_dtor);

__nodiscard i32
__fluid_arr_reserve(__fluid_arr_desc_t desc, usize min_capacity);

__nodiscard i32
__fluid_arr_shrink_to_fit(__fluid_arr_desc_t desc);

#endif /*<== <== [lifecycle & capacity] */
#if 1  /*==> ==> [mutators] */

__nodiscard i32
__fluid_arr_insert(__fluid_arr_desc_t desc, usize ins_pos,
                   void const *ins_data, usize ins_size);

void
__fluid_arr_erase(__fluid_arr_desc_t desc, usize pos, usize count,
                  opaque_dtor_fn elt_dtor);

__nodiscard i32
__fluid_arr_resize(__fluid_arr_desc_t desc, usize new_size,
                   opaque_dtor_fn elt_dtor, void const *fill_val);

#endif /*<== <== [mutators] */
#endif /*<== [private] */
#if 1  /*==> [private-single-evaluation] */
#if 1  /*==> ==> [accessors] */

#define _fluid_arr_bytesize(__fa, fa) \
({                                    \
  auto_type __fa = (fa);              \
  assert(__fa != nullptr);            \
  __fluid_arr_bytesize(__fa);         \
})

#define _fluid_arr_at(__fa, __i, fa, i) \
(*({                                    \
  auto_type __fa = (fa);                \
  usize     __i  = (i);                 \
  assert(__fa != nullptr);              \
  assert(__i < __fluid_arr_size(__fa)); \
  __fluid_arr_it_at(__fa, __i);         \
}))

#define _fluid_arr_last(__fa, fa)                       \
({                                                      \
  auto_type __fa = (fa);                                \
  assert(__fa != nullptr);                              \
  assert(__fluid_arr_size(__fa) > 0);                   \
  __fluid_arr_elt_at(__fa, __fluid_arr_size(__fa) - 1); \
})

#define _fluid_arr_it_at(__fa, __i, fa, i) \
({                                         \
  auto_type __fa = (fa);                   \
  usize     __i  = (i);                    \
  assert(__fa != nullptr);                 \
  assert(__i   <= __fluid_arr_size(__fa)); \
  __fluid_arr_it_at(__fa, __i);            \
})

#define _fluid_arr_it_end(__fa, fa) \
  _fluid_arr_it_at(__fa, UNISYM, fa, __fluid_arr_size(__fa))

#define _fluid_arr_it_penult(__fa, fa) \
({                                     \
  auto_type __fa = (fa);               \
  assert(__fa != nullptr);             \
  assert(__fluid_arr_size(__fa) > 0);  \
  (__fluid_arr_size(__fa) > 0)         \
    ? __fluid_arr_it_penult(__fa)      \
    : nullptr;                         \
})

#define _fluid_arr_it_index(__fa, __cit, fa, it) \
({                                               \
  auto_type                  __fa  = (fa);       \
  __fluid_arr_cit_type(__fa) __cit = (it);       \
  assert(__fa != nullptr);                       \
  assert(__cit >= __fluid_arr_it_begin(__fa));   \
  (__cit < __fluid_arr_it_end(__fa))             \
    ? __fluid_arr_it_index(__fa, __cit)          \
    : __fluid_arr_npos;                          \
})

#endif /*<== <== [accessors] */
#if 1  /*==> ==> [views] */

#define _fluid_arr_view_v(__fa, TView, fa) \
({                                         \
  auto_type __fa = (fa);                   \
  assert(__fa != nullptr);                 \
  __make_fluid_arr_view_v(TView, __fa);    \
})

#define _fluid_arr_view(__fa, fa) \
  _fluid_arr_view_v(__fa, __fluid_arr_view_type(__fa), fa)

#endif /*<== <== [views] */
#if 1  /*==> ==> [lifecycle & capacity] */

#define _fluid_arr_ctor_n(__fa, __init_data, __init_size, \
                            fa,   init_data,   init_size) \
({                                                        \
  auto_type                  __fa        = (fa);          \
  __fluid_arr_cit_type(__fa) __init_data = (init_data);   \
  usize                      __init_size = (init_size);   \
  __fluid_arr_ctor_n(__fluid_arr_describe(__fa),          \
                     __init_data,                         \
                     __init_size);                        \
})

#define _fluid_arr_ctor(__fa, __init_array, fa, init_array)        \
({                                                                 \
  auto_type __fa         = (fa);                                   \
  auto_type __init_array = &(init_array);                          \
  _fluid_arr_ctor_n(UNISYM, UNISYM, UNISYM,                        \
                    __fa, *__init_array, count_of(*__init_array)); \
})

#define _fluid_arr_from_n_v(__fa, __rc,               \
                            T, init_data, init_size)  \
({                                                    \
  T   __fa = {0};                                     \
  i32 __rc = 0;                                       \
  __rc = _fluid_arr_ctor_n(UNISYM, UNISYM, UNISYM,    \
                           &__fa,                     \
                           (init_data),               \
                           (init_size));              \
  assert_discard(__rc == 0);                          \
  __fa;                                               \
})

#define _fluid_arr_from_v(__fa, __rc, __pinit_array,   \
                          T, init_array)               \
({                                                     \
  T         __fa          = {0};                       \
  i32       __rc          = 0;                         \
  auto_type __pinit_array = &(init_array);             \
  __rc = _fluid_arr_ctor_n(UNISYM, UNISYM, UNISYM,     \
                            &__fa,                     \
                            *__pinit_array,            \
                            count_of(*__pinit_array)); \
  assert_discard(__rc == 0);                           \
  __fa;                                                \
})

#define _fluid_arr_from_n(__fa_type, __init_data,         \
                            init_data, init_size)         \
({                                                        \
  auto_type __init_data = (init_data);                    \
  typedef __fluid_arr(type_of_unqual(*__init_data))       \
    __fa_type;                                            \
  _fluid_arr_from_n_v(UNISYM, UNISYM,                     \
                      __fa_type, __init_data, init_size); \
})

#define _fluid_arr_from(__fa_type, __pinit_array, init_array) \
({                                                            \
  auto_type __pinit_array = &(init_array);                    \
  typedef __fluid_arr(type_of_unqual(**__pinit_array))        \
    __fa_type;                                                \
  _fluid_arr_from_v(UNISYM, UNISYM, UNISYM,                   \
                    __fa_type, *__pinit_array);               \
})

#define _fluid_arr_clear_with(__fa, __elt_dtor,       \
                                fa,   elt_dtor)       \
({                                                    \
  auto_type                  __fa       = (fa);       \
  __fluid_arr_elt_dtor(__fa) __elt_dtor = (elt_dtor); \
  __fluid_arr_clear(__fluid_arr_describe(__fa),       \
                    as_opaque_dtor_fn(__elt_dtor));   \
})

#define _fluid_arr_dtor_with(__fa, __elt_dtor,        \
                               fa,   elt_dtor)        \
({                                                    \
  auto_type                   __fa      = (fa);       \
  __fluid_arr_elt_dtor(__fa) __elt_dtor = (elt_dtor); \
  __fluid_arr_dtor(__fluid_arr_describe(__fa),        \
                   as_opaque_dtor_fn(__elt_dtor));    \
})

#endif /*<== <== [lifecycle & capacity] */
#if 1  /*==> ==> [mutators] */

#define _fluid_arr_insert(__fa, __ins_pos, __ins_data, __ins_size, \
                            fa,   ins_pos,   ins_data,   ins_size) \
({                                                                 \
  auto_type                  __fa       = (fa);                    \
  usize                      __ins_pos  = (ins_pos);               \
  __fluid_arr_cit_type(__fa) __ins_data = (ins_data);              \
  usize                      __ins_size = (ins_size);              \
  __fluid_arr_insert(__fluid_arr_describe(__fa),                   \
                     __ins_pos,                                    \
                     __ins_data,                                   \
                     __ins_size);                                  \
})

#define _fluid_arr_push_back(__fa, fa, elt) \
  _fluid_arr_insert(__fa, UNISYM, UNISYM, UNISYM, \
                    fa, __fluid_arr_size(__fa), elt, 1)

#define _fluid_arr_emplace_back(__fa, __elt, fa, init_list...) \
({                                                             \
  auto_type __fa  = (fa);                                      \
  auto_type __elt = __make_fluid_arr_elt(__fa, init_list);     \
  (0 == __fluid_arr_insert(__fluid_arr_describe(__fa),         \
                           __fluid_arr_size(__fa),             \
                           &__elt,                             \
                           1))                                 \
    ? __fluid_arr_it_penult(__fa)                              \
    : nullptr;                                                 \
})

#define _fluid_arr_emplace_front(__fa, __elt, fa, init_list...) \
({                                                              \
  auto_type __fa  = (fa);                                       \
  auto_type __elt = __make_fluid_arr_elt(__fa, init_list);      \
  (0 == __fluid_arr_insert(__fluid_arr_describe(__fa),          \
                           0,                                   \
                           &__elt,                              \
                           1))                                  \
    ? __fluid_arr_it_begin(__fa)                                \
    : nullptr;                                                  \
})

#define _fluid_arr_resize_fill_with(__fa, __new_size, __elt_dtor, __elt_dflt, \
                                      fa,   new_size,   elt_dtor,   elt_dflt) \
({                                                                            \
  auto_type                  __fa       = (fa);                               \
  usize                      __new_size = (new_size);                         \
  __fluid_arr_elt_dtor(__fa) __elt_dtor = (elt_dtor);                         \
  __fluid_arr_cit_type(__fa) __elt_dflt = (elt_dflt);                         \
  __fluid_arr_resize(__fluid_arr_describe(__fa),                              \
                     __new_size,                                              \
                     as_opaque_dtor_fn(__elt_dtor),                           \
                     __elt_dflt);                                             \
})

#define _fluid_arr_resize_emplace_with(__fa, __elt_dflt,                     \
                                       fa, new_size, elt_dtor, init_list...) \
({                                                                           \
  auto_type __fa       = (fa);                                               \
  auto_type __elt_dflt = __make_fluid_arr_elt(__fa, init_list);              \
  _fluid_arr_resize_fill_with(UNISYM, UNISYM, UNISYM, UNISYM,                \
                              __fa, new_size, elt_dtor, &__elt_dflt);        \
})

#define _fluid_arr_erase_with(__fa, __pos, __count, __elt_dtor, \
                                fa,   pos,   count,   elt_dtor) \
({                                                              \
  auto_type                  __fa       = (fa);                 \
  usize                      __pos      = (pos);                \
  usize                      __count    = (count);              \
  __fluid_arr_elt_dtor(__fa) __elt_dtor = (elt_dtor);           \
  __fluid_arr_erase(__fluid_arr_describe(__fa),                 \
                    __pos,                                      \
                    __count,                                    \
                    as_opaque_dtor_fn(__elt_dtor));             \
})

#define _fluid_arr_pop_back_with(__fa, __elt_dtor,    \
                                   fa,   elt_dtor)    \
do {                                                  \
  auto_type                  __fa       = (fa);       \
  __fluid_arr_elt_dtor(__fa) __elt_dtor = (elt_dtor); \
  assert(__fa != nullptr);                            \
  assert(__fluid_arr_size(__fa) > 0);                 \
  if (unlikely(__fluid_arr_size(__fa) == 0))          \
    break;                                            \
  __fluid_arr_erase(__fluid_arr_describe(__fa),       \
                    __fluid_arr_size(__fa) - 1,       \
                    1,                                \
                    as_opaque_dtor_fn(__elt_dtor));   \
} while (0)

#define _fluid_arr_pop_front_with(__fa, __elt_dtor,   \
                                    fa,   elt_dtor)   \
do {                                                  \
  auto_type                  __fa       = (fa);       \
  __fluid_arr_elt_dtor(__fa) __elt_dtor = (elt_dtor); \
  assert(__fa != nullptr);                            \
  assert(__fluid_arr_size(__fa) > 0);                 \
  if (unlikely(__fluid_arr_size(__fa) == 0))          \
    break;                                            \
  __fluid_arr_erase(__fluid_arr_describe(__fa),       \
                    0,                                \
                    1,                                \
                    as_opaque_dtor_fn(__elt_dtor));   \
} while (0)

#endif /*<== <== [mutators] */
#endif /*<== [private-single-evaluation] */
#if 1  /*==> [public-api] */
#if 1  /*==> ==> [type-declarator] */

#define struct_fluid_arr(Tag, T) __struct_fluid_arr(Tag, T)
#define fluid_arr(T)             __fluid_arr(T)

#endif /*<== <== [type-declarator] */
#if 1  /*==> ==> [accessors] */

#define fluid_arr_npos              __fluid_arr_npos
#define fluid_arr_data(fa)         ({ __fluid_arr_data(fa);      })
#define fluid_arr_size(fa)         ({ __fluid_arr_size(fa);      })
#define fluid_arr_capacity(fa)     ({ __fluid_arr_capacity(fa);  })
#define fluid_arr_empty(fa)        ({ __fluid_arr_size(fa) == 0; })
#define fluid_arr_bytesize(fa)     _fluid_arr_bytesize(UNISYM, fa)

#define fluid_arr_at(fa, i)        _fluid_arr_at(UNISYM, UNISYM, fa, i)
#define fluid_arr_first(fa)        fluid_arr_at(fa, 0)
#define fluid_arr_last(fa)         _fluid_arr_last(UNISYM, fa)

#define fluid_arr_it_at(fa, i)     _fluid_arr_it_at(UNISYM, UNISYM, fa, i)
#define fluid_arr_it_begin(fa)     fluid_arr_it_at(fa, 0)
#define fluid_arr_it_end(fa)       _fluid_arr_it_end(UNISYM, fa)
#define fluid_arr_it_penult(fa)    _fluid_arr_it_penult(UNISYM, fa)
#define fluid_arr_it_index(fa, it) _fluid_arr_it_index(UNISYM, UNISYM, fa, it)

#endif /*<== <== [accessors] */
#if 1  /*==> ==> [views] */

#define make_fluid_arr_view_v(TView, fa) \
  __make_fluid_arr_view_v(TView, fa)

#define make_fluid_arr_view(fa) \
  make_fluid_arr_view_v(__fluid_arr_view_type(fa), fa)

#define fluid_arr_view_v(TView, fa) \
  _fluid_arr_view_v(UNISYM, TView, fa)

#define fluid_arr_view(fa) \
  _fluid_arr_view(UNISYM, fa)

#endif /*<== <== [views] */
#if 1  /*==> ==> [lifecycle & capacity] */

#define fluid_arr_ctor_n(fa, init_data, init_size) \
  _fluid_arr_ctor_n(UNISYM, UNISYM, UNISYM, \
                    fa, init_data, init_size)

#define fluid_arr_ctor(fa, init_array) \
  _fluid_arr_ctor(UNISYM, UNISYM, fa, init_array)

#define fluid_arr_from_n_v(T, init_data, init_size) \
  _fluid_arr_from_n_v(UNISYM, UNISYM, T, init_data, init_size)

#define fluid_arr_from_v(T, init_array) \
  _fluid_arr_from_v(UNISYM, UNISYM, UNISYM, T, init_array)

#define fluid_arr_from_n(init_data, init_size) \
  _fluid_arr_from_n(UNIQUE_T(fluid_arr), UNISYM, \
                    init_data, init_size)

#define fluid_arr_from(init_array) \
  _fluid_arr_from(UNIQUE_T(fluid_arr), UNISYM, init_array)

#define fluid_arr_dtor_with(fa, elt_dtor) \
  _fluid_arr_dtor_with(UNISYM, UNISYM, \
                       fa, elt_dtor)

#define fluid_arr_dtor(fa) \
  fluid_arr_dtor_with(fa, nullptr)

#define fluid_arr_clear_with(fa, elt_dtor) \
  _fluid_arr_clear_with(UNISYM, UNISYM, \
                        fa, elt_dtor)

#define fluid_arr_clear(fa) \
  fluid_arr_clear_with(fa, nullptr)

#define fluid_arr_reserve(fa, min_capacity) \
  __fluid_arr_reserve(__fluid_arr_describe(fa), min_capacity)

#define fluid_arr_shrink_to_fit(fa) \
  __fluid_arr_shrink_to_fit(__fluid_arr_describe(fa))

#endif /*<== <== [lifecycle & capacity] */
#if 1  /*==> ==> [mutators] */

#define fluid_arr_insert(fa, ins_pos, ins_data, ins_size) \
  _fluid_arr_insert(UNISYM, UNISYM, UNISYM, UNISYM, \
                    fa, ins_pos, ins_data, ins_size)

#define fluid_arr_push_back(fa, elt) \
  _fluid_arr_push_back(UNISYM, fa, elt)

#define fluid_arr_push_front(fa, elt)  \
  fluid_arr_insert(fa, 0, elt, 1)

#define fluid_arr_emplace_back(fa, init_list...) \
  _fluid_arr_emplace_back(UNISYM, UNISYM, \
                          fa, init_list)

#define fluid_arr_emplace_front(fa, init_list...) \
  _fluid_arr_emplace_front(UNISYM, UNISYM, \
                           fa, init_list)


#define fluid_arr_resize_fill_with(fa, new_size, elt_dtor, elt_dflt) \
  _fluid_arr_resize_fill_with(UNISYM, UNISYM, UNISYM, UNISYM, \
                              fa, new_size, elt_dtor, elt_dflt)

#define fluid_arr_resize_with(fa, new_size, elt_dtor) \
  fluid_arr_resize_fill_with(fa, new_size, elt_dtor, nullptr)

#define fluid_arr_resize_fill(fa, new_size, elt_dflt) \
  fluid_arr_resize_fill_with(fa, new_size, nullptr, elt_dflt)

#define fluid_arr_resize(fa, new_size) \
  fluid_arr_resize_fill_with(fa, new_size, nullptr, nullptr)

#define fluid_arr_resize_emplace_with(fa, new_size, elt_dtor, init_list...) \
  _fluid_arr_resize_emplace_with(UNISYM, UNISYM, \
                                 fa, new_size, elt_dtor, init_list)

#define fluid_arr_resize_emplace(fa, new_size, init_list...) \
  fluid_arr_resize_emplace_with(fa, new_size, nullptr, init_list)


#define fluid_arr_erase_with(fa, pos, count, elt_dtor) \
  _fluid_arr_erase_with(UNISYM, UNISYM, UNISYM, UNISYM, \
                        fa, pos, count, elt_dtor)

#define fluid_arr_erase(fa, pos, count) \
  fluid_arr_erase_with(fa, pos, count, nullptr)


#define fluid_arr_pop_back_with(fa, elt_dtor) \
  _fluid_arr_pop_back_with(UNISYM, UNISYM, \
                           fa, elt_dtor)

#define fluid_arr_pop_back(fa) \
  fluid_arr_pop_back_with(fa, nullptr)

#define fluid_arr_pop_front_with(fa, elt_dtor) \
  _fluid_arr_pop_front_with(UNISYM, UNISYM, \
                            fa, elt_dtor)

#define fluid_arr_pop_front(fa) \
  fluid_arr_pop_front_with(fa, nullptr)

#endif /*<== <== [mutators] */
#if 1  /*==> ==> [looping] */

#define fluid_arr_for_each(it, fa)    \
  for ((it) = fluid_arr_it_begin(fa); \
       (it) < fluid_arr_it_end(fa);   \
       (it)++)

#define fluid_arr_idx_each(ix, it, fa) \
  for ((ix) = 0,                       \
       (it) = fluid_arr_it_begin(fa);  \
       (ix) < fluid_arr_size(fa);      \
       (ix)++,                         \
       (it)++)

#endif /*<== <== [looping] */
#endif /*<== [public-api] */

#include "../../__implementation/config.h"
#if USE_VI_LIB_IMPLEMENTATION
#include <errno.h>

#if 1  /*==> ==> [lifecycle & capacity] */

i32
__fluid_arr_ctor_n(__fluid_arr_desc_t desc,
                   void const *init_data, usize init_size)
{
  assert(desc.fa_alias != nullptr);
  assert(desc.elt_size != 0);
  assert(init_data != nullptr || init_size == 0);

  mem_zero(desc.fa_alias);
  if (init_size == 0)
    return 0;

  i32 rc = __fluid_arr_reserve(desc, init_size);
  if (rc < 0)
    return rc;

  mem_copy(__fluid_arr_data(desc.fa_alias),
           init_data,
           desc.elt_size * init_size);

  __fluid_arr_size(desc.fa_alias) = init_size;
  return 0;
}

void
__fluid_arr_dtor(__fluid_arr_desc_t desc, opaque_dtor_fn elt_dtor)
{
  assert(desc.fa_alias != nullptr);
  assert(desc.elt_size != 0);

  __fluid_arr_clear(desc, elt_dtor);
  mem_free(__fluid_arr_data(desc.fa_alias));
  mem_zero(desc.fa_alias);
}

void
__fluid_arr_clear(__fluid_arr_desc_t desc, opaque_dtor_fn elt_dtor)
{
  assert(desc.fa_alias != nullptr);
  assert(desc.elt_size != 0);

  u8          *arr_data = __fluid_arr_data(desc.fa_alias);
  usize const  arr_size = __fluid_arr_size(desc.fa_alias);

  if (elt_dtor && arr_size && arr_data) {
    for (usize i = 0; i < arr_size; ++i)
      elt_dtor(arr_data + (desc.elt_size * i));
  }

  __fluid_arr_size(desc.fa_alias) = 0;
}

i32
__fluid_arr_reserve(__fluid_arr_desc_t desc, usize min_capacity)
{
  assert(desc.fa_alias != nullptr);
  assert(desc.elt_size != 0);

  u8          *arr_data     = __fluid_arr_data(desc.fa_alias);
  usize const  arr_size     = __fluid_arr_size(desc.fa_alias);
  usize const  arr_capacity = __fluid_arr_capacity(desc.fa_alias);

  if (min_capacity <= arr_capacity)
    return 0;

  usize const ext_size     = min_capacity - arr_size;
  usize       new_size     = 0;
  usize       new_capacity = 0;
  i32         grow         = compute_growth_pow2(desc.elt_size, arr_size,  arr_capacity,
                                                 ext_size,     &new_size, &new_capacity);
  if (grow < 0)
    return grow;

  void *new_data = mem_alloc_n(new_capacity, desc.elt_size);
  if (!new_data)
    return -errno;

  if (arr_size != 0)
    mem_copy(new_data, arr_data, desc.elt_size * arr_size);

  mem_free(arr_data);
  __fluid_arr_data(desc.fa_alias)     = new_data;
  __fluid_arr_capacity(desc.fa_alias) = new_capacity;
  return 0;
}

i32
__fluid_arr_shrink_to_fit(__fluid_arr_desc_t desc)
{
  assert(desc.fa_alias != nullptr);
  assert(desc.elt_size != 0);

  u8          *arr_data     = __fluid_arr_data(desc.fa_alias);
  usize const  arr_size     = __fluid_arr_size(desc.fa_alias);
  usize const  arr_capacity = __fluid_arr_capacity(desc.fa_alias);

  usize const fit_capacity = arr_size;
  if (fit_capacity == arr_capacity)
    return 0;

  if (fit_capacity == 0) {
    mem_free(arr_data);
    __fluid_arr_data(desc.fa_alias)     = nullptr;
    __fluid_arr_capacity(desc.fa_alias) = 0;
    return 0;
  }

  void *fit_data = mem_alloc_n(fit_capacity, desc.elt_size);
  if (!fit_data)
    return -errno;

  mem_copy(fit_data, arr_data, desc.elt_size * fit_capacity);

  mem_free(arr_data);
  __fluid_arr_data(desc.fa_alias)     = fit_data;
  __fluid_arr_capacity(desc.fa_alias) = fit_capacity;
  return 0;
}

#endif /*<== <== [lifecycle & capacity] */
#if 1  /*==> ==> [mutators] */

i32
__fluid_arr_insert(__fluid_arr_desc_t desc, usize ins_pos,
                   void const *ins_data, usize ins_size)
{
  assert(desc.fa_alias != nullptr);
  assert(desc.elt_size != 0);
  assert(ins_data != nullptr || ins_size == 0);

  if (unlikely(ins_size == 0))
    return 0;

  u8          *arr_data     = __fluid_arr_data(desc.fa_alias);
  usize const  arr_size     = __fluid_arr_size(desc.fa_alias);
  usize const  arr_capacity = __fluid_arr_capacity(desc.fa_alias);

  usize new_size     = 0;
  usize new_capacity = 0;
  i32   grow =
    compute_growth_pow2(desc.elt_size, arr_size,  arr_capacity,
                        ins_size,     &new_size, &new_capacity);
  if (grow < 0)
    return grow;

  u8                *new_data;
  type_of(mem_move) *shift_op;
  if (grow > 0) {
    new_data = mem_alloc_n(new_capacity, desc.elt_size);
    if (!new_data)
      return -errno;

    shift_op = mem_copy;
  } else {
    new_data = arr_data;
    shift_op = mem_move;
  }

  ins_pos = min(ins_pos, arr_size);

  /* shift overlapping entries */
  if (ins_pos < arr_size) {
    shift_op(new_data + (desc.elt_size * (ins_pos + ins_size)),
             arr_data + (desc.elt_size * (ins_pos)),
                        (desc.elt_size * (arr_size - ins_pos)));
  }

  /* copy new entries */
  mem_copy(new_data + (desc.elt_size * ins_pos),
           ins_data,
           desc.elt_size * ins_size);

  if (new_data != arr_data) {
    /* copy old entries in the front on reallocation */
    if (ins_pos > 0)
      mem_copy(new_data, arr_data, desc.elt_size * ins_pos);

    mem_free(arr_data);
    __fluid_arr_data(desc.fa_alias)     = new_data;
    __fluid_arr_capacity(desc.fa_alias) = new_capacity;
  }

  __fluid_arr_size(desc.fa_alias) = new_size;
  return 0;
}

void
__fluid_arr_erase(__fluid_arr_desc_t desc, usize pos, usize count,
                  opaque_dtor_fn elt_dtor)
{
  assert(desc.fa_alias != nullptr);
  assert(desc.elt_size != 0);

  u8          *arr_data = __fluid_arr_data(desc.fa_alias);
  usize const  arr_size = __fluid_arr_size(desc.fa_alias);

  assert(pos   <= arr_size);
  assert(count <= arr_size - pos);

  if (unlikely(count == 0) || pos >= arr_size)
    return;

  count = min(count, arr_size - pos);

  if (elt_dtor && arr_data) {
    for (usize i = pos; i < pos + count; ++i)
      elt_dtor(arr_data + (desc.elt_size * i));
  }

  usize const shift_count = arr_size - (pos + count);
  if (shift_count > 0) {
    mem_move(arr_data + (desc.elt_size * (pos)),
             arr_data + (desc.elt_size * (pos + count)),
                        (desc.elt_size * (shift_count)));
  }

  __fluid_arr_size(desc.fa_alias) = arr_size - count;
}

i32
__fluid_arr_resize(__fluid_arr_desc_t desc, usize new_size,
                   opaque_dtor_fn elt_dtor, void const *elt_dflt)
{
  assert(desc.fa_alias != nullptr);
  assert(desc.elt_size != 0);

  u8          *arr_data = __fluid_arr_data(desc.fa_alias);
  usize const  arr_size = __fluid_arr_size(desc.fa_alias);

  if (unlikely(new_size == arr_size))
    return 0;

  if (new_size < arr_size) {
    if (elt_dtor && arr_data) {
      for (usize i = new_size; i < arr_size; ++i)
        elt_dtor(arr_data + (desc.elt_size * i));
    }
    __fluid_arr_size(desc.fa_alias) = new_size;
    return 0;
  }

  i32 rc = __fluid_arr_reserve(desc, new_size);
  if (rc < 0)
    return rc;

  arr_data = __fluid_arr_data(desc.fa_alias);

  usize const  add_size = new_size - arr_size;
  u8          *dst_data = arr_data + (desc.elt_size * arr_size);
  if (elt_dflt) {
    for (usize i = 0; i < add_size; ++i)
      mem_copy(dst_data + (desc.elt_size * i), elt_dflt, desc.elt_size);

  } else {
    mem_set(dst_data, 0, desc.elt_size * add_size);
  }
  __fluid_arr_size(desc.fa_alias) = new_size;
  return 0;
}

#endif /*<== <== [mutators] */

#if USE_VI_LIB_IMPLEMENTATION_EMBEDDED_TESTS
#include "../../__implementation/embedded_test.h"
#include "../../string/operations.h"

typedef struct {
  i32   id;
  char *label;
} __vi_lib_test_fluid_arr_elt_t;

static void
__vi_lib_test_fluid_arr_elt_dtor(__vi_lib_test_fluid_arr_elt_t *e)
{ mem_free(e->label); }

typedef fluid_arr(__vi_lib_test_fluid_arr_elt_t)
  __vi_lib_test_fluid_arr_t;

typedef mem_view(__vi_lib_test_fluid_arr_elt_t)
  __vi_lib_test_fluid_arr_view_t;

declare_implementation_embedded_test(fluid_arr_lifecycle_and_capacity)
{
  /* zero-initialization */
  __vi_lib_test_fluid_arr_t arr = {0};
  expect_true(fluid_arr_empty(&arr));
  expect_eq(fluid_arr_size(&arr), 0u);
  expect_eq(fluid_arr_capacity(&arr), 0u);
  expect_eq(fluid_arr_bytesize(&arr), 0u);
  expect_eq(fluid_arr_data(&arr), nullptr);

  /* `fluid_arr_ctor`, `fluid_arr_ctor_n`, `fluid_arr_from*`, `fluid_arr_from*_v` */
  i32 const raw[] = { 10, 20, 30 };

  fluid_arr(i32) fa_ctor;
  assert_eq(fluid_arr_ctor(&fa_ctor, raw), 0);
  expect_eq(fluid_arr_size(&fa_ctor), 3u);
  expect_eq(fluid_arr_at(&fa_ctor, 0), 10);
  expect_eq(fluid_arr_at(&fa_ctor, 2), 30);
  fluid_arr_dtor(&fa_ctor);

  fluid_arr(i32) fa_ctor_n;
  assert_eq(fluid_arr_ctor_n(&fa_ctor_n, raw + 1, 2), 0);
  expect_eq(fluid_arr_size(&fa_ctor_n), 2u);
  expect_eq(fluid_arr_first(&fa_ctor_n), 20);
  expect_eq(fluid_arr_last(&fa_ctor_n), 30);
  fluid_arr_dtor(&fa_ctor_n);

  auto_type fa_from = fluid_arr_from(raw);
  expect_eq(fluid_arr_size(&fa_from), 3u);
  expect_eq(fluid_arr_at(&fa_from, 1), 20);
  fluid_arr_at(&fa_from, 1) = 99;
  expect_eq(fluid_arr_at(&fa_from, 1), 99);
  fluid_arr_dtor(&fa_from);

  auto_type fa_from_n = fluid_arr_from_n(raw, 2);
  expect_eq(fluid_arr_size(&fa_from_n), 2u);
  expect_eq(fluid_arr_last(&fa_from_n), 20);
  fluid_arr_dtor(&fa_from_n);

  typedef struct_fluid_arr(__vi_lib_test_i32_arr, i32) __vi_lib_test_i32_arr_t;
  __vi_lib_test_i32_arr_t fa_from_v = fluid_arr_from_v(__vi_lib_test_i32_arr_t, raw);
  expect_eq(fluid_arr_size(&fa_from_v), 3u);
  fluid_arr_dtor(&fa_from_v);

  __vi_lib_test_i32_arr_t fa_from_nv = fluid_arr_from_n_v(__vi_lib_test_i32_arr_t, raw + 1, 2);
  expect_eq(fluid_arr_size(&fa_from_nv), 2u);
  fluid_arr_dtor(&fa_from_nv);

  /* `fluid_arr_reserve` */
  fluid_arr_dtor(&arr);
  assert_eq(fluid_arr_reserve(&arr, 4), 0);
  expect_true(fluid_arr_empty(&arr));
  expect_eq(fluid_arr_capacity(&arr), 4u);

  assert_eq(fluid_arr_reserve(&arr, 2), 0);
  expect_eq(fluid_arr_capacity(&arr), 4u);

  assert_eq(fluid_arr_reserve(&arr, 10), 0);
  expect_ge(fluid_arr_capacity(&arr), 10u);

  /* populate, inspect `fluid_arr_as_view`, then `fluid_arr_clear_with` */
  assert_ne(fluid_arr_emplace_back(&arr, .id = 1, .label = str_dup("alpha")), nullptr);
  assert_ne(fluid_arr_emplace_back(&arr, .id = 2, .label = str_dup("beta")), nullptr);
  expect_eq(fluid_arr_size(&arr), 2u);
  expect_eq(fluid_arr_bytesize(&arr), 2u * size_of(__vi_lib_test_fluid_arr_elt_t));

  auto_type view_v = fluid_arr_view_v(__vi_lib_test_fluid_arr_view_t, &arr);
  static_assert(compatible_types(type_of(view_v), __vi_lib_test_fluid_arr_view_t), "");

  auto_type view = fluid_arr_view(&arr);
  expect_eq(mem_view_size(&view), 2u);
  expect_eq(mem_view_at(&view, 0).id, 1);
  expect_eq(mem_view_at(&view, 1).id, 2);

  fluid_arr_clear_with(&arr, __vi_lib_test_fluid_arr_elt_dtor);
  expect_true(fluid_arr_empty(&arr));
  expect_ge(fluid_arr_capacity(&arr), 10u);

  /* `fluid_arr_shrink_to_fit` & `fluid_arr_dtor_with` */
  assert_ne(fluid_arr_emplace_back(&arr, .id = 3, .label = str_dup("gamma")), nullptr);
  assert_eq(fluid_arr_shrink_to_fit(&arr), 0);
  expect_eq(fluid_arr_size(&arr), 1u);
  expect_eq(fluid_arr_capacity(&arr), 1u);

  fluid_arr_dtor_with(&arr, __vi_lib_test_fluid_arr_elt_dtor);
  expect_true(fluid_arr_empty(&arr));
  expect_eq(fluid_arr_capacity(&arr), 0u);
  expect_eq(fluid_arr_data(&arr), nullptr);
}

declare_implementation_embedded_test(fluid_arr_insert_and_emplace)
{
  fluid_arr(i32) arr = {0};

  /* `fluid_arr_push_back` & `fluid_arr_push_front` */
  i32 v1 = 10;
  i32 v2 = 20;
  i32 v0 = 5;
  assert_eq(fluid_arr_push_back(&arr, &v1), 0);
  assert_eq(fluid_arr_push_back(&arr, &v2), 0);
  assert_eq(fluid_arr_push_front(&arr, &v0), 0);

  expect_eq(fluid_arr_size(&arr), 3u);
  expect_eq(fluid_arr_at(&arr, 0), 5);
  expect_eq(fluid_arr_at(&arr, 1), 10);
  expect_eq(fluid_arr_at(&arr, 2), 20);

  /* `fluid_arr_insert` (middle, out-of-bounds clamped to end, and empty slice) */
  i32 mid[] = { 12, 15, 18 };
  assert_eq(fluid_arr_insert(&arr, 2, mid, count_of(mid)), 0);
  expect_eq(fluid_arr_size(&arr), 6u);
  expect_eq(fluid_arr_at(&arr, 1), 10);
  expect_eq(fluid_arr_at(&arr, 2), 12);
  expect_eq(fluid_arr_at(&arr, 3), 15);
  expect_eq(fluid_arr_at(&arr, 4), 18);
  expect_eq(fluid_arr_at(&arr, 5), 20);

  i32 tail = 99;
  assert_eq(fluid_arr_insert(&arr, 999, &tail, 1), 0);
  expect_eq(fluid_arr_last(&arr), 99);
  assert_eq(fluid_arr_insert(&arr, 0, nullptr, 0), 0);
  expect_eq(fluid_arr_size(&arr), 7u);

  fluid_arr_dtor(&arr);

  /* `fluid_arr_emplace_back` & `fluid_arr_emplace_front` */
  __vi_lib_test_fluid_arr_t entries = {0};

  __vi_lib_test_fluid_arr_elt_t *p1 =
    fluid_arr_emplace_back(&entries, .id = 1, .label = str_dup("one"));
  assert_ne(p1, nullptr);
  expect_eq(p1->id, 1);

  __vi_lib_test_fluid_arr_elt_t *p0 =
    fluid_arr_emplace_front(&entries, .id = 0, .label = str_dup("zero"));
  assert_ne(p0, nullptr);
  expect_eq(p0->id, 0);

  expect_eq(fluid_arr_size(&entries), 2u);
  expect_eq(fluid_arr_first(&entries).id, 0);
  expect_eq(fluid_arr_last(&entries).id, 1);

  fluid_arr_dtor_with(&entries, __vi_lib_test_fluid_arr_elt_dtor);
}

declare_implementation_embedded_test(fluid_arr_resize_erase_and_looping)
{
  /* `fluid_arr_resize`, `fluid_arr_resize_fill`, `fluid_arr_resize_emplace` */
  fluid_arr(i32) nums = {0};

  assert_eq(fluid_arr_resize(&nums, 3), 0);
  expect_eq(fluid_arr_size(&nums), 3u);
  expect_eq(fluid_arr_at(&nums, 0), 0);
  expect_eq(fluid_arr_at(&nums, 2), 0);

  i32 fill = 7;
  assert_eq(fluid_arr_resize_fill(&nums, 5, &fill), 0);
  expect_eq(fluid_arr_size(&nums), 5u);
  expect_eq(fluid_arr_at(&nums, 3), 7);
  expect_eq(fluid_arr_at(&nums, 4), 7);

  assert_eq(fluid_arr_resize_emplace(&nums, 7, 42), 0);
  expect_eq(fluid_arr_size(&nums), 7u);
  expect_eq(fluid_arr_at(&nums, 5), 42);
  expect_eq(fluid_arr_at(&nums, 6), 42);

  /* `fluid_arr_for_each` & `fluid_arr_idx_each` */
  i32  sum = 0;
  i32 *it = nullptr;
  fluid_arr_for_each(it, &nums)
    sum += *it;
  expect_eq(sum, 98);

  usize idx = 0;
  fluid_arr_idx_each(idx, it, &nums) {
    if (idx < 3)
      expect_eq(*it, 0);
    else if (idx < 5)
      expect_eq(*it, 7);
    else
      expect_eq(*it, 42);
  }

  /* `fluid_arr_erase`, `fluid_arr_pop_front`, `fluid_arr_pop_back` */
  fluid_arr_erase(&nums, 1, 3);
  expect_eq(fluid_arr_size(&nums), 4u);
  expect_eq(fluid_arr_at(&nums, 0), 0);
  expect_eq(fluid_arr_at(&nums, 1), 7);
  expect_eq(fluid_arr_at(&nums, 2), 42);
  expect_eq(fluid_arr_at(&nums, 3), 42);

  fluid_arr_pop_front(&nums);
  expect_eq(fluid_arr_size(&nums), 3u);
  expect_eq(fluid_arr_first(&nums), 7);

  fluid_arr_pop_back(&nums);
  expect_eq(fluid_arr_size(&nums), 2u);
  expect_eq(fluid_arr_last(&nums), 42);

  fluid_arr_dtor(&nums);

  /* `fluid_arr_resize_with`, `fluid_arr_erase_with`, `fluid_arr_pop_*_with` */
  __vi_lib_test_fluid_arr_t entries = {0};

  for (i32 i = 0; i < 5; ++i) {
    assert_ne(fluid_arr_emplace_back(&entries, .id = i, .label = str_dup("item")), nullptr);
  }

  fluid_arr_pop_front_with(&entries, __vi_lib_test_fluid_arr_elt_dtor);
  expect_eq(fluid_arr_size(&entries), 4u);
  expect_eq(fluid_arr_first(&entries).id, 1);

  fluid_arr_pop_back_with(&entries, __vi_lib_test_fluid_arr_elt_dtor);
  expect_eq(fluid_arr_size(&entries), 3u);
  expect_eq(fluid_arr_last(&entries).id, 3);

  fluid_arr_erase_with(&entries, 1, 1, __vi_lib_test_fluid_arr_elt_dtor);
  expect_eq(fluid_arr_size(&entries), 2u);
  expect_eq(fluid_arr_at(&entries, 0).id, 1);
  expect_eq(fluid_arr_at(&entries, 1).id, 3);

  fluid_arr_resize_with(&entries, 1, __vi_lib_test_fluid_arr_elt_dtor);
  expect_eq(fluid_arr_size(&entries), 1u);
  expect_eq(fluid_arr_first(&entries).id, 1);

  fluid_arr_dtor_with(&entries, __vi_lib_test_fluid_arr_elt_dtor);
}

#endif // USE_VI_LIB_IMPLEMENTATION_EMBEDDED_TESTS
#endif // USE_VI_LIB_IMPLEMENTATION
#endif // __VI_CONTAINERS__ARRAY__FLUID_H
