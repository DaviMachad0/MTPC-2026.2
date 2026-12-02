#include "fw.h"
int cfg_parse_int(const char *s, int *out) {
  int sign = 1, v = 0;
  if (*s == '-') { sign = -1; s++; }
  if (*s == 0) return -1;
  while (*s) {
    if (*s < '0' || *s > '9') return -1;
    v = v * 10 + (*s - '0');
    if (v > CFG_MAX) return -2;
    s++;
  }
  *out = sign * v;
  return 0;
}
