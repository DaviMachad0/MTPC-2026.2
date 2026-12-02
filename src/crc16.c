#include "fw.h"
uint16_t crc16(const uint8_t *d, unsigned n) {
  uint16_t crc = 0xFFFF;
  for (unsigned i = 0; i < n; i++) {
    crc ^= (uint16_t)d[i] << 8;
    for (int b = 0; b < 8; b++) {
      if (crc & 0x8000) crc = (crc << 1) ^ 0x1021;
      else crc = crc << 1;
    }
  }
  return crc;
}
