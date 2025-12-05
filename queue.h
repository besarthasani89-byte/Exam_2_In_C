//Besart Hasani

#ifndef QUEUE_H
#define QUEUE_H

#include <stdbool.h>
#include <stddef.h>

typedef struct cq_queue cq_queue;

cq_queue *cq_create(size_t size);          /* size > 2, pre-allocates nodes */
void cq_destroy(cq_queue *q);

bool cq_write(cq_queue *q, int value);     /* overwrites oldest when full */
bool cq_read(cq_queue *q, int *out);       /* false if empty, no deletion */

void cq_make_empty(cq_queue *q);           /* keeps nodes, drops data */
size_t cq_capacity(const cq_queue *q);
size_t cq_count(const cq_queue *q);
bool cq_full(const cq_queue *q);

/* resize in place; new_size > 2; drops oldest if needed */
bool cq_resize(cq_queue *q, size_t new_size);

#endif
