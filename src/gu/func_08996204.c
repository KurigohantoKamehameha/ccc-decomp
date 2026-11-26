/* 0x08996204 — matches GCC 3.3.3 PSP build (tools/gcc33) -O2 -G0 -mabi=eabi -mlong32 -mgp32 -mno-abicalls -mips2 -mgas -msplit-addresses -mtune=r4000 -msingle-float -frename-registers. */
typedef struct GuCtx { unsigned int* start; unsigned int* stall; unsigned int* current; char pad0[4]; int f10; char pad1[136]; int f9C; int fA0; int fA4; int scissor_enable; int sx0; int sy0; int sx1; int sy1; int fBC; int fC0; int fC4; int fC8; int fCC; int fD0; int fD4; int near_plane; int far_plane; int depth_offset; int fragment_2x; int tfx; int tcc; int proj; int mapmode; char pad2[4]; } GuCtx;
typedef struct GuState { char pad0[8]; int display_on; int fC; int f10; unsigned int edram; int list0; int list1; char pad1[4]; int psm; int frame_width; int f2C; int disp_buffer; int depth_buffer; int depth_width; int f3C; int f40; unsigned int states; struct GuCtx* ctx; GuCtx contexts[5]; } GuState;
extern GuState D_08AF2C84;
#define G D_08AF2C84
#define gu (G.ctx)
static inline void sendCommandi(int cmd, int argument){ *(gu->current++) = (cmd << 24) | argument; }
static inline void sendCommandf(int cmd, float argument){ union { float f; unsigned int i; } t; t.f = argument; sendCommandi(cmd, t.i >> 8); }
void func_089976DC(GuCtx*, int, int);
typedef struct { void (*f0)(void); void (*f4)(void); void (*f8)(void); void (*fC)(int, int, int); } Hooks; extern Hooks D_08AF31BC;
void sceDisplaySetFrameBuf(void*, int, int, int);
int func_08996204(void){
 int t;
 if (D_08AF31BC.f0) D_08AF31BC.f0();
 t = G.f2C; G.f2C = G.disp_buffer; G.disp_buffer = t;
 if (G.display_on == 1) sceDisplaySetFrameBuf((void*)(G.edram + G.disp_buffer), G.frame_width, G.psm, 0);
 if (D_08AF31BC.f4) D_08AF31BC.f4();
 if (D_08AF31BC.fC) D_08AF31BC.fC(G.psm, G.f2C, G.frame_width);
 return G.f2C; }
