#include <string.h>
#include "fw.h"
int frame_encode(const uint8_t *p, unsigned n, uint8_t *out, unsigned cap) {
  if (n > FR_MAX) return -1;
  if (cap < n + 4) return -2;
  out[0] = FR_START;
  out[1] = (uint8_t)n;
  memcpy(out + 2, p, n);
  uint16_t c = crc16(out + 1, n + 1);
  out[2 + n] = (uint8_t)(c >> 8);
  out[3 + n] = (uint8_t)(c & 0xFF);
  return (int)(n + 4);
}
int frame_decode(const uint8_t *f, unsigned len, uint8_t *p, unsigned cap) {
  if (len < 4) return -1;
  if (f[0] != FR_START) return -2;
  unsigned n = f[1];
  if (n > FR_MAX) return -3;
  if (len != n + 4) return -4;
  if (cap < n) return -5;
  uint16_t c = crc16(f + 1, n + 1);
  if ((c >> 8) != f[2 + n] || (c & 0xFF) != f[3 + n]) return -6;
  memcpy(p, f + 2, n);
  return (int)n;
}
