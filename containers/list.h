// Copyright (c) 2026 vacuum-infinitum
// SPDX-License-Identifier: MIT
//
// Type-safe intrusive circular doubly-linked list inspired by Linux's <linux/list.h>.
//
// Differences from Linux kernel's <linux/list.h>:
//  - Typed head `list(T)` enforces compile-time type compatibility via `static_assert`
//    and deduces entry types automatically (no manual `list_entry()` casts per call).
//  - Iterators (`list_for_each*`, `list_first`, `list_last`) terminate at `nullptr`
//    instead of wrapping to an invalid `container_of` address around the head sentinel.
//  - Unlinked nodes are reset to `nullptr` (orphan state) instead of poison addresses,
//    making double-unlink safe in userspace.
//  - Unified `dir` parameter (`next` / `prev`) covers forward and reverse operations.
//  - Includes optional heap allocation/destruction helpers (`list_emplace*`, `list_dtor*`).
//
// Example:
//  struct task {
//    i32         id;
//    char       *label;
//    list_node;
//    list_node_m(urgent_link);
//  };
//
//  typedef struct_list   (task_list,   struct task)              task_list_t;
//  typedef struct_list_m (urgent_list, struct task, urgent_link) urgent_list_t;
//
//  static void task_dtor(struct task *t) { free(t->label); }
//
//  task_list_t   tasks   = list_init(&tasks);
//  urgent_list_t urgents;
//  list_ctor(&urgents);
//
//  // 1. Heap-emplace nodes into the main list
//  struct task *t1 = list_emplace_prev(&tasks, .id = 1, .label = strfmt("init"));
//  struct task *t2 = list_emplace_prev(&tasks, .id = 2, .label = strfmt("sync"));
//  struct task *t3 = list_emplace_next(&tasks, .id = 0, .label = strfmt("boot"));
//
//  // 2. Link a subset into a second list via custom member `urgent_link`
//  if (t1) list_insert_prev_m(&urgents, t1, urgent_link);
//  if (t3) list_insert_prev_m(&urgents, t3, urgent_link);
//
//  // 3. Forward and reverse traversal
//  struct task *it;
//  list_for_each_next(it, &tasks)
//    pr_outln("task #%d: %s", it->id, it->label);
//
//  list_for_each_prev_m(it, &urgents, urgent_link)
//    pr_outln("urgent #%d: %s", it->id, it->label);
//
//  // 4. Safe mid-loop removal while iterating
//  struct task *tmp;
//  list_for_each_next_safe(it, tmp, &tasks) {
//    if (it->id == 2) {
//      list_remove(&tasks, it);
//      task_dtor(it);
//      free(it);
//    }
//  }
//
//  // 5. Extract from front of secondary list without freeing
//  struct task *popped = list_extract_next_m(&urgents, urgent_link);
//  if (popped)
//    pr_outln("popped urgent: %s", popped->label);
//
//  // 6. Unlink remaining urgent nodes and destroy all heap tasks
//  list_while_extract_next_m(it, &urgents, urgent_link)
//    noop();
//
//  list_dtor_custom(&tasks, task_dtor);

#ifndef __VI_CONTAINERS__LIST_H
#define __VI_CONTAINERS__LIST_H

#include "../compiler.h"
#include "../memory.h"


struct __list_node {
  struct __list_node *prev;
  struct __list_node *next;
};

#define __to_list_entry container_of


static inline void
__list_node_make_orphan(struct __list_node *node)
{
  node->prev = nullptr;
  node->next = nullptr;
}

static inline void
__list_node_link_self(struct __list_node *node)
{
  node->prev = node;
  node->next = node;
}

static inline bool
__list_node_is_orphan(struct __list_node *node)
{
  return !node->prev && !node->next;
}

static inline bool
__list_node_is_self_linked(struct __list_node *node)
{
  return node->prev == node
      && node->next == node;
}

static inline void
__list_node_link(struct __list_node *prev, struct __list_node *next)
{
  prev->next = next;
  next->prev = prev;
}

static inline struct __list_node *
__list_node_unlink(struct __list_node *node)
{
  if (__list_node_is_orphan(node))
    return node;

  __list_node_link(node->prev, node->next);
  __list_node_make_orphan(node);
  return node;
}

static inline struct __list_node *
__list_node_insert(struct __list_node *node,
                   struct __list_node *after,
                   struct __list_node *before)
{
  __list_node_link(after, node);
  __list_node_link(node, before);
  return node;
}


static inline void
__list_ctor(struct __list_node *head)
{
  __list_node_link_self(head);
}

static inline usize
__list_size(struct __list_node *head)
{
  struct __list_node *node;
  usize               size = 0;

  assert(!__list_node_is_orphan(head));

  for (node = head->next; node != head; node = node->next)
    ++size;

  return size;
}

static inline bool
__list_empty(struct __list_node *head)
{
  assert(!__list_node_is_orphan(head));
  return __list_node_is_self_linked(head);
}

static inline struct __list_node *
__list_insert_prev(struct __list_node *head, struct __list_node *node)
{
  assert(!__list_node_is_orphan(head));
  return __list_node_insert(node, head->prev, head);
}

static inline struct __list_node *
__list_insert_next(struct __list_node *head, struct __list_node *node)
{
  assert(!__list_node_is_orphan(head));
  return __list_node_insert(node, head, head->next);
}

static inline struct __list_node *
__list_extract_prev(struct __list_node *head)
{
  assert(!__list_node_is_orphan(head));
  return !__list_empty(head) ?
    __list_node_unlink(head->prev) :
    nullptr;
}

static inline struct __list_node *
__list_extract_next(struct __list_node *head)
{
  assert(!__list_node_is_orphan(head));
  return !__list_empty(head) ?
    __list_node_unlink(head->next) :
    nullptr;
}


#define __struct_list(Tag, TEntry, THead) \
  struct Tag { union {                    \
    struct __list_node self;              \
    struct {                              \
      struct __list_node *prev;           \
      struct __list_node *next;           \
    };                                    \
    struct {                              \
      TEntry *__entry_type_holder;        \
      void   *__padding;                  \
    };                                    \
  }; }

#define __list(TEntry, THead)                 __struct_list(, TEntry, THead)
#define __list_self(list)                     (&(list)->self)
#define __list_get(dir, list)                 (list)->dir
#define __list_entry_type_holder(list)        (list)->__entry_type_holder
#define __list_entry_type(list)               type_of_at(__list_entry_type_holder(list))

#define __list_entry_member(entry, member)    (&(entry)->member)
#define __list_entry_get(dir, entry, member)  (__list_entry_member(entry, member)->dir)


#define list_node_m(member) \
  struct __list_node member

#define struct_list_m(Tag, TEntry, member) \
  __struct_list(Tag, TEntry, type_of_member(TEntry, member))

#define list_m(TEntry, member) \
  struct_list_m(, TEntry, member)

#define __list_get_m(dir, list, member) \
  __to_list_entry(__list_get(dir, list), \
                  __list_entry_type(list), member)

#define list_get_is_head_m(dir, list) \
  (__list_self(list) == __list_get(dir, list))

#define list_get_m(dir, list, member) \
  (!list_get_is_head_m(dir, list)     \
    ? __list_get_m(dir, list, member) \
    : nullptr)                        \

#define __list_entry_get_m(dir, entry, member)          \
  __to_list_entry(__list_entry_get(dir, entry, member), \
                  type_of_at(entry), member)

#define list_entry_get_is_head_m(dir, list, entry, member)      \
  (!(entry) ||                                                  \
   (__list_self(list) == __list_entry_get(dir, entry, member))) \

#define list_entry_get_m(dir, list, entry, member)     \
  (!list_entry_get_is_head_m(dir, list, entry, member) \
    ? __list_entry_get_m(dir, entry, member)           \
    : nullptr)                                         \

#define list_entry_unlink_m(entry, member) \
  __list_node_unlink(__list_entry_member(entry, member))

#define list_remove_m(list, entry, member)                     \
({                                                             \
  static_assert(is_compatible(entry,                           \
                              __list_entry_type_holder(list)), \
                "type mismatch in list_remove_m");             \
  list_entry_unlink_m(entry, member);                          \
})

#define __list_insert_m(dir, list, entry, member)         \
  __list_insert_##dir(__list_self(list),                  \
                      __list_entry_member(entry, member))

#define list_insert_m(dir, list, entry, member)                \
({                                                             \
  static_assert(is_compatible(entry,                           \
                              __list_entry_type_holder(list)), \
                "type mismatch in list_insert_m");             \
  __list_insert_m(dir, list, entry, member);                   \
})

#define __list_emplace_m(__entry, dir, list, member, init_list...)    \
({                                                                    \
  __auto __entry = make_malloc_v(__list_entry_type(list), init_list); \
  if (__entry != nullptr)                                             \
    list_insert_m(dir, list, __entry, member);                        \
  __entry;                                                            \
})

#define list_emplace_m(dir, list, member, init_list...) \
  __list_emplace_m(UNISYM, dir, list, member, init_list)

#define __list_extract_m(__node, dir, list, member)            \
({                                                             \
  __auto __node = __list_extract_##dir(__list_self(list));     \
  __node != nullptr                                            \
    ? __to_list_entry(__node, __list_entry_type(list), member) \
    : nullptr;                                                 \
})

#define list_extract_m(dir, list, member) \
  __list_extract_m(UNISYM, dir, list, member)

#define list_for_each_m(dir, entry, list, member)             \
  for ((entry)  = list_get_m(dir, list, member);              \
       (entry) != nullptr;                                    \
       (entry)  = list_entry_get_m(dir, list, entry, member))

#define list_for_each_safe_m(dir, entry, tmp, list, member)  \
  for ((entry) = list_get_m(dir, list, member),              \
       (tmp)   = list_entry_get_m(dir, list, entry, member); \
       (entry) != nullptr;                                   \
       (entry) = (tmp),                                      \
       (tmp)   = list_entry_get_m(dir, list, entry, member))

#define list_while_extract_m(dir, entry, list, member) \
  while (((entry) = list_extract_m(dir, list, member)))

#define __list_clear_custom_m(__entry, __entry_dtor,               \
                              dir, list, entry_dtor, member)       \
({                                                                 \
  void (* __entry_dtor)(__list_entry_type(list) *) = (entry_dtor); \
  __list_entry_type(list) *__entry;                                \
  list_while_extract_m(dir, __entry, list, member) {               \
    if (__entry_dtor)                                              \
      __entry_dtor(__entry);                                       \
    free(__entry);                                                 \
  }                                                                \
})

#define list_clear_custom_m(dir, list, entry_dtor, member) \
  __list_clear_custom_m(UNISYM, UNISYM, dir, list, entry_dtor, member)

#define list_clear_m(dir, list, member) \
  list_clear_custom_m(dir, list, nullptr, member)

#define list_dtor_custom_m(list, entry_dtor, member) \
  list_clear_custom_m(prev, list, entry_dtor, member)

#define list_dtor_m(list, member) \
  list_clear_m(prev, list, member)


#define __list_member_name                        __m_list_node
#define list_node                                 list_node_m(__list_member_name)

#define struct_list(Tag, TEntry)                  __struct_list(Tag, TEntry, struct __list_node)
#define list(TEntry)                              __list(TEntry, struct __list_node)

#define list_init(list)        \
  {                            \
    .next = __list_self(list), \
    .prev = __list_self(list), \
  }

#define list_ctor(list)                           __list_ctor  (__list_self(list))
#define list_size(list)                           __list_size  (__list_self(list))
#define list_empty(list)                          __list_empty (__list_self(list))

#define list_get_is_head(dir, list)               list_get_is_head_m(dir, list, __list_member_name)
#define list_get(dir, list)                       list_get_m(dir, list, __list_member_name)
#define list_first(list)                          list_get(next, list)
#define list_last(list)                           list_get(prev, list)

#define list_entry_get_is_head(dir, list, entry)  list_entry_get_is_head_m(dir, list, entry, __list_member_name)
#define list_entry_get(dir, list, entry)          list_entry_get_m(dir, list, entry, __list_member_name)
#define list_entry_next(list, entry)              list_entry_get(next, list, entry)
#define list_entry_prev(list, entry)              list_entry_get(prev, list, entry)
#define list_entry_unlink(entry)                  list_entry_unlink_m(entry, __list_member_name)

#define list_insert(dir, list, entry)             list_insert_m(dir, list, entry, __list_member_name)
#define list_insert_next(list, entry)             list_insert(next, list, entry)
#define list_insert_prev(list, entry)             list_insert(prev, list, entry)

#define list_remove(list, entry)                  list_remove_m(list, entry, __list_member_name)

#define list_emplace(dir, list, init_list...)     list_emplace_m(dir, list, __list_member_name, init_list)
#define list_emplace_next(list, init_list...)     list_emplace(next, list, init_list)
#define list_emplace_prev(list, init_list...)     list_emplace(prev, list, init_list)

#define list_extract(dir, list)                   list_extract_m(dir, list, __list_member_name)
#define list_extract_next(list)                   list_extract(next, list)
#define list_extract_prev(list)                   list_extract(prev, list)

#define list_for_each(dir, entry, list)           list_for_each_m(dir, entry, list, __list_member_name)
#define list_for_each_next(entry, list)           list_for_each(next, entry, list)
#define list_for_each_prev(entry, list)           list_for_each(prev, entry, list)

#define list_for_each_safe(dir, entry, tmp, list) list_for_each_safe_m(dir, entry, tmp, list, __list_member_name)
#define list_for_each_next_safe(entry, tmp, list) list_for_each_safe(next, entry, tmp, list)
#define list_for_each_prev_safe(entry, tmp, list) list_for_each_safe(prev, entry, tmp, list)

#define list_while_extract(dir, entry, list)      list_while_extract_m(dir, entry, list, __list_member_name)
#define list_while_extract_next(entry, list)      list_while_extract(next, entry, list)
#define list_while_extract_prev(entry, list)      list_while_extract(prev, entry, list)

#define list_clear_custom(dir, list, entry_dtor)  list_clear_custom_m(dir, list, entry_dtor, __list_member_name)
#define list_clear(dir, list)                     list_clear_m(dir, list, __list_member_name)
#define list_dtor_custom(list, entry_dtor)        list_dtor_custom_m(list, entry_dtor, __list_member_name)
#define list_dtor(list)                           list_dtor_m(list, __list_member_name)

#endif // __VI_CONTAINERS__LIST_H
