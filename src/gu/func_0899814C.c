/* 0x0899814C — matches GCC 3.3.3 PSP build (tools/gcc33) -O2 -G0 -mabi=eabi -mlong32 -mgp32 -mno-abicalls -mips2 -mgas -msplit-addresses -mtune=r4000 -msingle-float -frename-registers. */
typedef struct GuCtx { unsigned int* start; unsigned int* stall; unsigned int* current; char pad0[4]; int f10; char pad1[136]; int f9C; int fA0; int fA4; char pad2[20]; int fBC; int fC0; int fC4; int fC8; int fCC; int fD0; int fD4; char pad3[12]; int fragment_2x; int tfx; int tcc; int proj; int mapmode; char pad4[4]; } GuCtx;
typedef struct GuState { char pad0[8]; int display_on; int fC; int f10; unsigned int edram; int list0; int list1; char pad1[4]; int psm; int frame_width; int f2C; int disp_buffer; int depth_buffer; int depth_width; int f3C; int f40; unsigned int states; struct GuCtx* ctx; GuCtx contexts[5]; } GuState;
extern GuState D_08AF2C84;
#define G D_08AF2C84
#define gu (G.ctx)
static inline void sendCommandi(int cmd, int argument){ *(gu->current++) = (cmd << 24) | argument; }
static inline void sendCommandf(int cmd, float argument){ union { float f; unsigned int i; } t; t.f = argument; sendCommandi(cmd, t.i >> 8); }
static inline void sc(GuCtx* c, int cmd, int a){ *(c->current++) = (cmd << 24) | a; }
void func_0899814C(GuCtx* c, int mode, unsigned int color){
 if (mode & 1){ sc(c, 85, color & 0xffffff); sc(c, 88, color >> 24); }
 if (mode & 2) sc(c, 86, color & 0xffffff);
 if (mode & 4) sc(c, 87, color & 0xffffff); }
