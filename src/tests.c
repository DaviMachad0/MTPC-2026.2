#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "fw.h"
static int failed;
#define CHECK(c) do { if (!(c)) { failed = 1; return; } } while (0)

static void t_rb_basic(void) { rb_t r; uint8_t v; rb_init(&r);
  CHECK(rb_push(&r,1)==0 && rb_push(&r,2)==0 && rb_push(&r,3)==0);
  CHECK(rb_pop(&r,&v)==0 && v==1); CHECK(rb_pop(&r,&v)==0 && v==2);
  CHECK(rb_pop(&r,&v)==0 && v==3); CHECK(rb_pop(&r,&v)==-1); }
static void t_rb_full(void) { rb_t r; rb_init(&r);
  for (int i=0;i<RB_CAP;i++) CHECK(rb_push(&r,(uint8_t)i)==0);
  CHECK(rb_push(&r,99)==-1); }
static void t_rb_wrap(void) { rb_t r; uint8_t v; rb_init(&r);
  for (int i=0;i<RB_CAP;i++) rb_push(&r,(uint8_t)i);
  for (int i=0;i<20;i++) { CHECK(rb_pop(&r,&v)==0 && v==i); }
  for (int i=0;i<20;i++) CHECK(rb_push(&r,(uint8_t)(100+i))==0);
  for (int i=20;i<RB_CAP;i++) { CHECK(rb_pop(&r,&v)==0 && v==i); }
  for (int i=0;i<20;i++) { CHECK(rb_pop(&r,&v)==0 && v==100+i); } }
static void t_crc_vec(void) { CHECK(crc16((const uint8_t*)"123456789",9)==0x29B1); CHECK(crc16(NULL,0)==0xFFFF); }
static void t_fr_roundtrip(void) { uint8_t p[3]={1,2,3}, f[20], o[16];
  CHECK(frame_encode(p,3,f,sizeof f)==7); CHECK(frame_decode(f,7,o,sizeof o)==3);
  CHECK(memcmp(o,p,3)==0); }
static void t_fr_badstart(void) { uint8_t p[2]={9,8}, f[20], o[16]; frame_encode(p,2,f,sizeof f);
  f[0]=0x7F; CHECK(frame_decode(f,6,o,sizeof o)==-2); }
static void t_fr_badcrc(void) { uint8_t p[2]={9,8}, f[20], o[16]; frame_encode(p,2,f,sizeof f);
  f[5]^=0x01; CHECK(frame_decode(f,6,o,sizeof o)==-6); }
static void t_fr_toolong(void) { uint8_t p[17]={0}, f[32]; CHECK(frame_encode(p,17,f,sizeof f)==-1); }
static void t_fr_short(void) { uint8_t f[4]={0x7E,0,0,0}, o[4]; CHECK(frame_decode(f,3,o,sizeof o)==-1); }
static void t_fr_lenmis(void) { uint8_t p[2]={9,8}, f[20], o[16]; frame_encode(p,2,f,sizeof f);
  CHECK(frame_decode(f,7,o,sizeof o)==-4); }
static void t_flt_const(void) { flt_t f; flt_init(&f); for (int i=0;i<6;i++) CHECK(flt_update(&f,100)==100); }
static void t_flt_ramp(void) { flt_t f; flt_init(&f);
  CHECK(flt_update(&f,0)==0); CHECK(flt_update(&f,10)==5); CHECK(flt_update(&f,20)==10); CHECK(flt_update(&f,30)==15); }
static void t_flt_slide(void) { flt_t f; flt_init(&f); for (int i=0;i<4;i++) flt_update(&f,0);
  CHECK(flt_update(&f,40)==10); CHECK(flt_update(&f,40)==20); }
static void t_alm(void) { alm_t a; alm_init(&a,100,50);
  CHECK(alm_update(&a,99)==0); CHECK(alm_update(&a,100)==1); CHECK(alm_update(&a,70)==1);
  CHECK(alm_update(&a,40)==0); CHECK(alm_update(&a,70)==0); }
static void t_cfg(void) { int v=0; CHECK(cfg_parse_int("123",&v)==0 && v==123);
  CHECK(cfg_parse_int("-45",&v)==0 && v==-45); CHECK(cfg_parse_int("",&v)==-1);
  CHECK(cfg_parse_int("12a",&v)==-1); CHECK(cfg_parse_int("1001",&v)==-2); }
static int drain(pl_t *p, uint8_t *pay) { uint8_t fr[8], v;
  for (int i=0;i<8;i++) { if (rb_pop(&p->tx,&v)!=0) return -1; fr[i]=v; }
  return frame_decode(fr,8,pay,4); }
static void t_pl_flow(void) { pl_t p; pl_init(&p,100,50); uint8_t pay[4];
  int16_t in[9]={0,0,0,0,400,0,0,0,0}; int al[9]={0,0,0,0,1,1,1,1,0}; int av[9]={0,0,0,0,100,100,100,100,0};
  for (int i=0;i<9;i++) { CHECK(pl_sample(&p,in[i])==al[i]); CHECK(drain(&p,pay)==4);
    CHECK(pay[0]==i && pay[1]==al[i]); CHECK((int16_t)((pay[2]<<8)|pay[3])==av[i]); } }
static void t_pl_overflow(void) { pl_t p; pl_init(&p,100,50);
  for (int i=0;i<4;i++) CHECK(pl_sample(&p,5)==0);
  CHECK(pl_sample(&p,5)==-2); }

typedef struct { int it; void (*fn)(void); } test_t;
static const test_t T[] = {
 {1,t_rb_basic},{1,t_rb_full},{1,t_rb_wrap},{2,t_crc_vec},
 {3,t_fr_roundtrip},{3,t_fr_badstart},{3,t_fr_badcrc},{3,t_fr_toolong},{3,t_fr_short},{3,t_fr_lenmis},
 {4,t_flt_const},{4,t_flt_ramp},{4,t_flt_slide},{5,t_alm},{6,t_cfg},{7,t_pl_flow},{7,t_pl_overflow} };
int main(int argc, char **argv) { int k = argc > 1 ? atoi(argv[1]) : 8;
  for (unsigned i=0;i<sizeof T/sizeof T[0];i++) if (T[i].it <= k) T[i].fn();
  return failed; }
