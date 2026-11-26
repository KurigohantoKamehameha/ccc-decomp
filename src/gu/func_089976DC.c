/* 0x089976DC — matches Sony psp-gcc 1.7.1 (GCC 3.3.3) -O2 -G0 -frename-registers. */
typedef struct GuCtx { unsigned int* start; unsigned int* stall; unsigned int* current; int fC; int f10; char pad0[128]; int f94; int f98; int f9C; int fA0; int fA4; int scissor_enable; int sx0; int sy0; int sx1; int sy1; int fBC; int fC0; int fC4; int fC8; int fCC; int fD0; int fD4; int near_plane; int far_plane; int depth_offset; int fragment_2x; int tfx; int tcc; int proj; int mapmode; int fF8; } GuCtx;
typedef struct GuState { int inited; int f4; int display_on; int fC; int f10; unsigned int edram; int list0; int list1; int f20; int psm; int frame_width; int f2C; int disp_buffer; int depth_buffer; int depth_width; int f3C; int f40; unsigned int states; struct GuCtx* ctx; GuCtx contexts[5]; } GuState;
extern GuState D_08AF2C84;
#define G D_08AF2C84
#define gu (G.ctx)
#define sendCommandi(cmd, argument) (*(gu->current++) = ((cmd) << 24) | (argument))
static inline void sendCommandf(int cmd, float argument){ union { float f; unsigned int i; } t; t.f = argument; sendCommandi(cmd, t.i >> 8); }
#define sc(c, cmd, a) (*((c)->current++) = ((cmd) << 24) | (a))
void func_089976DC(GuCtx* c, int state, int status){
 int v, a;
 switch (state){
 case 0: sc(c, 34, status); break;
 case 1: sc(c, 35, status); break;
 case 2:
  if (status){ int y0 = c->sy0, x0 = c->sx0, y1 = c->sy1, x1 = c->sx1; c->scissor_enable = 1; sc(c, 212, (y0 << 10) | x0); sc(c, 213, (y1 << 10) | x1); sc(c, 21, 0); sc(c, 22, (y1 << 10) | x1); }
  else { int h = c->fA4 - 1, w = c->fA0 - 1; c->scissor_enable = 0; sc(c, 212, 0); sc(c, 213, (h << 10) | w); sc(c, 21, 0); sc(c, 22, (h << 10) | w); }
  break;
 case 3: sc(c, 36, status); break;
 case 4: sc(c, 33, status); break;
 case 5: sc(c, 29, status); break;
 case 6: sc(c, 32, status); break;
 case 7: sc(c, 31, status); break;
 case 8: sc(c, 28, status); break;
 case 9: sc(c, 30, status); break;
 case 10: sc(c, 23, status); break;
 case 11: sc(c, 24, status); break;
 case 12: sc(c, 25, status); break;
 case 13: sc(c, 26, status); break;
 case 14: sc(c, 27, status); break;
 case 15: sc(c, 37, status); break;
 case 16: sc(c, 38, status); break;
 case 17: sc(c, 39, status); break;
 case 18: sc(c, 40, status); break;
 case 19: sc(c, 81, status); break;
 case 20: sc(c, 56, status); break;
 case 21:
  if (status) c->fragment_2x = 1; else c->fragment_2x = 0;
  { int t = c->tcc, f = c->fragment_2x; sc(c, 201, (f << 16) | (t << 8) | c->tfx); } break;
 } }
