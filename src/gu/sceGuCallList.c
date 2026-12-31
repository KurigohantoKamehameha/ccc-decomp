#include "game/ref.h"
#include "game/addr.h"

typedef struct GuCtx { REF(unsigned int) start; REF(unsigned int) stall; REF(unsigned int) current; char pad0[144]; int f9C; int fA0; int fA4; char pad1[20]; int fBC; int fC0; int fC4; int fC8; int fCC; int fD0; int fD4; char pad2[12]; int fragment_2x; int tfx; int tcc; int proj; int mapmode; char pad3[4]; } GuCtx;
typedef struct GuState { char pad0[8]; int display_on; char pad1[4]; int f10; unsigned int edram; int list0; int list1; char pad2[4]; int psm; int frame_width; int f2C; int disp_buffer; int depth_buffer; int depth_width; int f3C; int f40; unsigned int states; REF(struct GuCtx) ctx; GuCtx contexts[5]; } GuState;
extern GuState D_08AF2C84;
#define G D_08AF2C84
#define gu (G.ctx)
static inline void sendCommandi(int cmd, Addr argument){ *(gu->current++) = (cmd << 24) | argument; }
static inline void sendCommandf(int cmd, float argument){ union { float f; unsigned int i; } t; t.f = argument; sendCommandi(cmd, t.i >> 8); }
int guCheckStall(void);
int sceGuCallList(const void* list){
 UAddr list_addr = (UAddr)list;
 if (G.f10 == 1){ sendCommandi(14, ((list_addr >> 16) & 0xfff) | 0x110000); sendCommandi(12, list_addr & 0xffff); }
 else { sendCommandi(16, ((list_addr >> 24) & 0xf) << 16); sendCommandi(10, list_addr & 0xffffff); }
 return __builtin_allegrex_min(guCheckStall(), 0); }
