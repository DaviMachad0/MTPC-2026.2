#ifndef FW_H
#define FW_H
#include <stdint.h>
#define RB_CAP 32
#define FR_START 0x7E
#define FR_MAX 16
#define FLT_N 4
#define CFG_MAX 1000
typedef struct { uint8_t buf[RB_CAP]; unsigned head, tail, count; } rb_t;
void rb_init(rb_t *r); int rb_push(rb_t *r, uint8_t v); int rb_pop(rb_t *r, uint8_t *v);
uint16_t crc16(const uint8_t *d, unsigned n);
int frame_encode(const uint8_t *p, unsigned n, uint8_t *out, unsigned cap);
int frame_decode(const uint8_t *f, unsigned len, uint8_t *p, unsigned cap);
typedef struct { int16_t w[FLT_N]; unsigned idx, cnt; int32_t sum; } flt_t;
void flt_init(flt_t *f); int16_t flt_update(flt_t *f, int16_t x);
typedef struct { int state; int16_t hi, lo; } alm_t;
void alm_init(alm_t *a, int16_t hi, int16_t lo); int alm_update(alm_t *a, int16_t v);
int cfg_parse_int(const char *s, int *out);
typedef struct { flt_t f; alm_t a; rb_t tx; unsigned seq; } pl_t;
void pl_init(pl_t *p, int16_t hi, int16_t lo); int pl_sample(pl_t *p, int16_t raw);
#endif
