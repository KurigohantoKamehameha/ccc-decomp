/* 0x0899728C — matches GCC 3.3.3 PSP build (tools/gcc33) -O2 -G0 -mabi=eabi -mlong32 -mgp32 -mno-abicalls -mips2 -mgas -msplit-addresses -mtune=r4000 -msingle-float -frename-registers -fpsp-reassoc. */
typedef struct GuCtx { unsigned int* start; unsigned int* stall; unsigned int* current; int fC; int f10; char pad0[128]; int f94; int f98; int f9C; int fA0; int fA4; int scissor_enable; int sx0; int sy0; int sx1; int sy1; int fBC; int fC0; int fC4; int fC8; int fCC; int fD0; int fD4; int near_plane; int far_plane; int depth_offset; int fragment_2x; int tfx; int tcc; int proj; int mapmode; int fF8; } GuCtx;
typedef struct GuState { int inited; int f4; int display_on; int fC; int f10; unsigned int edram; int list0; int list1; int f20; int psm; int frame_width; int f2C; int disp_buffer; int depth_buffer; int depth_width; int f3C; int f40; unsigned int states; struct GuCtx* ctx; GuCtx contexts[5]; } GuState;
extern GuState D_08AF2C84;
#define G D_08AF2C84
#define gu (G.ctx)
#define sendCommandi(cmd, argument) (*(gu->current++) = ((cmd) << 24) | (argument))
static inline void sendCommandf(int cmd, float argument){ union { float f; unsigned int i; } t; t.f = argument; sendCommandi(cmd, t.i >> 8); }
#define sc(c, cmd, a) (*((c)->current++) = ((cmd) << 24) | (a))
static inline int getExp(int v){ return 31 - __builtin_allegrex_clz(v); }
void func_0899728C(int mipmap, int width, int height, int tbw, const void* tbp){
 int ew = getExp(width), eh = getExp(height);
 sc(gu, 0xA8 + mipmap, ((((unsigned int)tbp) >> 24) & 0xf) << 16 | tbw);
 sc(gu, 0xA0 + mipmap, ((unsigned int)tbp) & 0xffffff);
 sc(gu, 0xB8 + mipmap, (eh << 8) | ew);
 sc(gu, 0xCB, 0); }
