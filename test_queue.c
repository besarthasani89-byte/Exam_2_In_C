// Besart Hasani

#include "queue.h"
#include <assert.h>
#include <stdio.h>

static void test_basic_rw(void) {
  cq_queue *q = cq_create(3);
  assert(q);
  int v;

  assert(cq_count(q) == 0);
  assert(!cq_full(q));

  assert(cq_write(q, 1));
  assert(cq_write(q, 2));
  assert(cq_count(q) == 2);

  assert(cq_read(q, &v) && v == 1);
  assert(cq_read(q, &v) && v == 2);
  assert(cq_count(q) == 0);
  assert(!cq_read(q, &v));

  cq_destroy(q);
}

static void test_overwrite(void) {
  cq_queue *q = cq_create(3);
  assert(q);
  int v;

  cq_write(q, 10);
  cq_write(q, 20);
  cq_write(q, 30);
  assert(cq_full(q));

  cq_write(q, 40); /* overwrites 10 */
  assert(cq_full(q));
  assert(cq_read(q, &v) && v == 20);
  assert(cq_read(q, &v) && v == 30);
  assert(cq_read(q, &v) && v == 40);
  assert(!cq_read(q, &v));

  cq_destroy(q);
}

static void test_make_empty(void) {
  cq_queue *q = cq_create(4);
  int v;
  cq_write(q, 1);
  cq_write(q, 2);
  cq_make_empty(q);
  assert(cq_count(q) == 0);
  assert(!cq_read(q, &v));
  cq_write(q, 3);
  assert(cq_read(q, &v) && v == 3);
  cq_destroy(q);
}

static void test_resize_up_down(void) {
  cq_queue *q = cq_create(3);
  int v;

  cq_write(q, 1);
  cq_write(q, 2);
  cq_write(q, 3);

  assert(cq_resize(q, 5));
  assert(cq_capacity(q) == 5);
  cq_write(q, 4);
  cq_write(q, 5);
  assert(cq_full(q));

  /* shrink and drop oldest (1,2) to reach size 3 */
  assert(cq_resize(q, 3));
  assert(cq_capacity(q) == 3);
  assert(cq_count(q) == 3);
  assert(cq_read(q, &v) && v == 3);
  assert(cq_read(q, &v) && v == 4);
  assert(cq_read(q, &v) && v == 5);
  assert(!cq_read(q, &v));

  cq_destroy(q);
}

int main(void) {
  test_basic_rw();
  test_overwrite();
  test_make_empty();
  test_resize_up_down();
  printf("All tests passed successfully.\n");
  return 0;
}
