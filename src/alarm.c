#include "fw.h"
void alm_init(alm_t *a, int16_t hi, int16_t lo) { a->state = 0; a->hi = hi; a->lo = lo; }
int alm_update(alm_t *a, int16_t v) {
  if (!a->state) {
    if (v >= a->hi) a->state = 1;
  } else {
    if (v <= a->lo) a->state = 0;
  }
  return a->state;
}
