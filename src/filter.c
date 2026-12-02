#include <string.h>
#include "fw.h"
void flt_init(flt_t *f) { memset(f, 0, sizeof *f); }
int16_t flt_update(flt_t *f, int16_t x) {
  if (f->cnt == FLT_N) f->sum -= f->w[f->idx];
  else f->cnt++;
  f->w[f->idx] = x;
  f->sum += x;
  f->idx = (f->idx + 1) % FLT_N;
  return (int16_t)(f->sum / (int32_t)f->cnt);
}
