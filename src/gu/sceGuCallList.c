/* 0x08996074 — matches GCC 3.3.3 PSP build (tools/gcc33) -O2 -G0 -mabi=eabi -mlong32 -mgp32 -mno-abicalls -mips2 -mgas -msplit-addresses -mtune=r4000 -msingle-float -frename-registers. */
typedef struct GuCtx { unsigned int* start; unsigned int* stall; unsigned int* current; char pad0[144]; int f9C; int fA0; int fA4; char pad1[20]; int fBC; int fC0; int fC4; int fC8; int fCC; int fD0; int fD4; char pad2[12]; int fragment_2x; int tfx; int tcc; int proj; int mapmode; char pad3[4]; } GuCtx;
typedef struct GuState { char pad0[8]; int display_on; char pad1[4]; int f10; unsigned int edram; int list0; int list1; char pad2[4]; int psm; int frame_width; int f2C; int disp_buffer; int depth_buffer; int depth_width; int f3C; int f40; unsigned int states; struct GuCtx* ctx; GuCtx contexts[5]; } GuState;
extern GuState D_08AF2C84;
#define G D_08AF2C84
#define gu (G.ctx)
static inline void sendCommandi(int cmd, int argument){ *(gu->current++) = (cmd << 24) | argument; }
static inline void sendCommandf(int cmd, float argument){ union { float f; unsigned int i; } t; t.f = argument; sendCommandi(cmd, t.i >> 8); }
void func_089976DC(GuCtx*, int, int);
int guCheckStall(void);
int sceGuCallList(const void* list){
 unsigned int list_addr = (unsigned int)list;
 if (G.f10 == 1){ sendCommandi(14, ((list_addr >> 16) & 0xfff) | 0x110000); sendCommandi(12, list_addr & 0xffff); }
 else { sendCommandi(16, ((list_addr >> 24) & 0xf) << 16); sendCommandi(10, list_addr & 0xffffff); }
 return __builtin_allegrex_min(guCheckStall(), 0); }
