#include "fw.h"
void rb_init(rb_t *r) { r->head = 0; r->tail = 0; r->count = 0; }
int rb_push(rb_t *r, uint8_t v) {
  if (r->count >= RB_CAP) return -1;
  r->buf[r->head] = v;
  r->head = (r->head + 1) % RB_CAP;
  r->count++;
  return 0;
}
int rb_pop(rb_t *r, uint8_t *v) {
  if (r->count == 0) return -1;
  *v = r->buf[r->tail];
  r->tail = (r->tail + 1) % RB_CAP;
  r->count--;
  return 0;
}
