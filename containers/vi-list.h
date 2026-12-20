#ifndef __VI_LIST_H
#define __VI_LIST_H

#include "../core/vi-member.h"

typedef struct vi_list vi_list;

struct vi_list {
  vi_list *next;
  vi_list *prev;
};

static inline void
vi_list_init(vi_list *root)
{
  root->next = root;
  root->prev = root;
}

static inline void
vi_list_link(vi_list *prev, vi_list *next)
{
  next->prev = prev;
  prev->next = next;
}

static inline void
vi_list_unlink(vi_list *node)
{
  vi_list_link(node->prev, node->next);
  node->next = NULL;
  node->prev = NULL;
}

static inline void
vi_list_insert(vi_list *new, vi_list *prev, vi_list *next)
{
  vi_list_link(new, next);
  vi_list_link(prev, new);
}

static inline void
vi_list_insert_first(vi_list *new, vi_list *root)
{
  vi_list_insert(new, root, root->next);
}

static inline void
vi_list_insert_last(vi_list *new, vi_list *root)
{
  vi_list_insert(new, root->prev, root);
}

static inline bool
vi_list_empty(vi_list *root)
{
  return root->next == root;
}

#define vi_list_entry(ptr, type, member) \
  vi_container_of(ptr, type, member)

#define vi_list_first_entry(ptr, type, member) \
  vi_list_entry((ptr)->next, type, member)

#define vi_list_last_entry(ptr, type, member) \
  vi_list_entry((ptr)->prev, type, member)

#define vi_list_next_entry(ptr, member) \
  vi_list_entry((ptr)->member.next, typeof(*(ptr)), member)

#define vi_list_prev_entry(ptr, root, member) \
  vi_list_entry((ptr)->member.prev, typeof(*(ptr)), member)

#define vi_list_for_each_next(node, root) \
  for ((node)  = (root)->next;            \
       (node) != (root);                  \
       (node)  = (node)->next)

#define vi_list_for_each_prev(node, root) \
  for ((node)  = (root)->prev;            \
       (node) != (root);                  \
       (node)  = (node)->prev)

#define vi_list_for_each_next_safe(node, save, root) \
  for ((node)  = (root)->next,                       \
       (save)  = (node)->next;                       \
       (node) != (root);                             \
       (node)  = (save),                             \
       (save)  = (node)->next)

#define vi_list_for_each_prev_safe(node, save, root) \
  for ((node)  = (root)->prev,                       \
       (save)  = (node)->prev;                       \
       (node) != (root);                             \
       (node)  = (save),                             \
       (save)  = (node)->prev)

static inline size_t
vi_list_size(vi_list *root)
{
  vi_list *node;
  size_t   size = 0;

  vi_list_for_each_next(node, root)
    ++size;

  return size;
}

#define vi_list_for_each_next_entry(entry, root, member)              \
  for ((entry) = vi_list_first_entry(root, typeof(*(entry)), member); \
      &(entry)->member != (root);                                     \
       (entry) = vi_list_next_entry(entry, member))

#define vi_list_for_each_prev_entry(entry, root, member)             \
  for ((entry) = vi_list_last_entry(root, typeof(*(entry)), member); \
      &(entry)->member != (root);                                    \
       (entry) = vi_list_prev_entry(entry, member))

#define vi_list_for_each_next_entry_safe(entry, save, head, member)   \
  for ((entry) = vi_list_first_entry(root, typeof(*(entry)), member), \
       (save)  = vi_list_next_entry(entry, member);                   \
      &(entry)->member != (root);                                     \
       (entry) = (save),                                              \
       (save)  = vi_list_next_entry(entry, member))

#define vi_list_for_each_prev_entry_safe(entry, save, head, member)  \
  for ((entry) = vi_list_last_entry(root, typeof(*(entry)), member), \
       (save)  = vi_list_prev_entry(entry, member);                  \
      &(entry)->member != (root);                                    \
       (entry) = (save),                                             \
       (save)  = vi_list_prev_entry(entry, member))

#endif//__VI_LIST_H
