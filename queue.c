// Besart Hasani

#include "queue.h"
#include <assert.h>
#include <stdlib.h>

typedef struct cq_node {
  int data;
  bool filled;
  struct cq_node *next;
} cq_node;

struct cq_queue {
  cq_node *head;       /* the data that is the oldest */
  cq_node *next_write; /* where the next write goes */
  size_t capacity;
  size_t count;
};

static cq_node *alloc_ring(size_t size) {
  cq_node *first = malloc(sizeof(cq_node));
  if (!first)
    return NULL;
  first->filled = false;
  cq_node *prev = first;
  for (size_t i = 1; i < size; ++i) {
    cq_node *n = malloc(sizeof(cq_node));
    if (!n) {
      cq_node *cur = first;
      for (size_t j = 0; j < i; ++j) {
        cq_node *tmp = cur->next;
        free(cur);
        cur = tmp;
      }
      return NULL;
    }
    n->filled = false;
    prev->next = n;
    prev = n;
  }
  prev->next = first;
  return first;
}

cq_queue *cq_create(size_t size) {
  if (size <= 2)
    return NULL;
  cq_node *ring = alloc_ring(size);
  if (!ring)
    return NULL;

  cq_queue *q = malloc(sizeof(cq_queue));
  if (!q) {
    cq_node *cur = ring->next;
    while (cur != ring) {
      cq_node *tmp = cur->next;
      free(cur);
      cur = tmp;
    }
    free(ring);
    return NULL;
  }

  q->head = ring;
  q->next_write = ring;
  q->capacity = size;
  q->count = 0;
  return q;
}

void cq_destroy(cq_queue *q) {
  if (!q)
    return;
  cq_node *start = q->head;
  cq_node *cur = start->next;
  while (cur != start) {
    cq_node *tmp = cur->next;
    free(cur);
    cur = tmp;
  }
  free(start);
  free(q);
}

bool cq_write(cq_queue *q, int value) {
  if (!q)
    return false;
  q->next_write->data = value;
  q->next_write->filled = true;

  if (q->count == q->capacity) {
    q->head = q->head->next; /* overwrite oldest */
  } else {
    q->count++;
  }

  q->next_write = q->next_write->next;
  return true;
}

bool cq_read(cq_queue *q, int *out) {
  if (!q || q->count == 0)
    return false;
  if (out)
    *out = q->head->data;
  q->head->filled = false;
  q->head = q->head->next;
  q->count--;
  return true;
}

void cq_make_empty(cq_queue *q) {
  if (!q)
    return;
  cq_node *cur = q->head;
  for (size_t i = 0; i < q->capacity; ++i) {
    cur->filled = false;
    cur = cur->next;
  }
  q->count = 0;
  q->head = q->next_write;
}

size_t cq_capacity(const cq_queue *q) { return q ? q->capacity : 0; }
size_t cq_count(const cq_queue *q) { return q ? q->count : 0; }
bool cq_full(const cq_queue *q) { return q && q->count == q->capacity; }

static cq_node *find_prev(const cq_queue *q, cq_node *node) {
  cq_node *cur = node;
  for (size_t i = 0; i < q->capacity; ++i) {
    if (cur->next == node)
      return cur;
    cur = cur->next;
  }
  return NULL;
}

bool cq_resize(cq_queue *q, size_t new_size) {
  if (!q || new_size <= 2)
    return false;
  if (new_size == q->capacity)
    return true;

  size_t old_capacity = q->capacity;

  if (new_size > old_capacity) {
    size_t to_add = new_size - old_capacity;
    cq_node *tail = q->head;
    for (size_t i = 1; i < old_capacity; ++i)
      tail = tail->next;

    cq_node *first_new = NULL;
    cq_node *orig_tail = tail;

    for (size_t i = 0; i < to_add; ++i) {
      cq_node *n = malloc(sizeof(cq_node));
      if (!n) {
        cq_node *cur = first_new;
        for (size_t j = 0; j < i; ++j) {
          cq_node *tmp = cur->next;
          free(cur);
          cur = tmp;
        }
        orig_tail->next = q->head;
        return false;
      }
      n->filled = false;
      n->next = q->head;
      tail->next = n;
      tail = n;
      if (!first_new)
        first_new = n;
    }
    q->capacity = new_size;
    if (q->count == old_capacity)
      q->next_write = first_new; /* first empty after grow */
    return true;
  }

  /* shrink */
  size_t to_remove = old_capacity - new_size;
  size_t empty_slots = q->capacity - q->count;

  while (to_remove && empty_slots) { /* drop empty nodes first */
    cq_node *victim = q->next_write; /* first empty slot */
    cq_node *prev = find_prev(q, victim);
    if (!prev)
      return false;
    prev->next = victim->next;
    if (q->head == victim)
      q->head = victim->next;
    q->next_write = victim->next;
    free(victim);
    q->capacity--;
    to_remove--;
    empty_slots--;
  }

  while (to_remove--) { /* drop oldest filled nodes */
    cq_node *victim = q->head;
    cq_node *prev = find_prev(q, victim);
    if (!prev)
      return false;
    prev->next = victim->next;
    q->head = victim->next;
    if (q->next_write == victim)
      q->next_write = victim->next;
    if (victim->filled && q->count > 0)
      q->count--;
    free(victim);
    q->capacity--;
  }

  if (q->count == 0) {
    q->next_write = q->head;
  } else if (q->count == q->capacity) {
    q->next_write = q->head; /* full means head is also next write */
  } else {
    while (q->next_write->filled)
      q->next_write = q->next_write->next;
  }
  return true;
}
