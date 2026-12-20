#ifndef __VI_MEMBER_H
#define __VI_MEMBER_H

#include "vi-types.h"
#include "vi-compiler.h"

#include <assert.h>

#define vi_member(type, member)      (vi_null(type)->member)
#define vi_member_type(type, member) typeof(vi_member(type, member))
#define vi_member_size(type, member) sizeof(vi_member(type, member))

#ifdef offsetof
  #define vi_offset_of(type, member) ((size_t)(offsetof(type, member)))
#else
  #define vi_offset_of(type, member) ((size_t)(&vi_member(type, member)))
#endif

#ifdef container_of
  #define vi_container_of(ptr, type, member) container_of(ptr, type, member)
#else
  #define vi_container_of(ptr, type, member) ({                     \
    void *__mptr = (void *)(ptr);                                   \
    static_assert(vi_same_type(*(ptr), vi_member(type, member)) ||  \
                  vi_same_type(*(ptr), void),                       \
                  "pointer type mismatch in vi_container_of()");    \
    ((type *)(__mptr - vi_offset_of(type, member)));                \
  })
#endif

#ifdef container_of_const
  #define vi_container_of_const(ptr, type, member) container_of_const(ptr, type, member)
#else
  #define vi_container_of_const(ptr, type, member)                                  \
    _Generic(ptr,                                                                   \
      typeof(*(ptr)) const *: ((type const *)(vi_container_of(ptr, type, member))), \
      default:                ((type       *)(vi_container_of(ptr, type, member)))  \
    )
#endif

#endif//__VI_MEMBER_H
