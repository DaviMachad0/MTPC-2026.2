#include "fw.h"
void pl_init(pl_t *p, int16_t hi, int16_t lo) {
  flt_init(&p->f); alm_init(&p->a, hi, lo); rb_init(&p->tx); p->seq = 0;
}
int pl_sample(pl_t *p, int16_t raw) {
  int16_t s = flt_update(&p->f, raw);
  int st = alm_update(&p->a, s);
  uint8_t pay[4], fr[FR_MAX + 4];
  pay[0] = (uint8_t)p->seq++;
  pay[1] = (uint8_t)st;
  pay[2] = (uint8_t)((uint16_t)s >> 8);
  pay[3] = (uint8_t)((uint16_t)s & 0xFF);
  int n = frame_encode(pay, 4, fr, sizeof fr);
  if (n < 0) return -1;
  for (int i = 0; i < n; i++)
    if (rb_push(&p->tx, fr[i]) < 0) return -2;
  return st;
}
