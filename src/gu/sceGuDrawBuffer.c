/* 0x089962CC — matches GCC 3.3.3 PSP build (tools/gcc33) -O2 -G0 -mabi=eabi -mlong32 -mgp32 -mno-abicalls -mips2 -mgas -msplit-addresses -mtune=r4000 -msingle-float -frename-registers -fpsp-reassoc. */
typedef struct GuCtx { unsigned int* start; unsigned int* stall; unsigned int* current; int fC; int f10; char pad0[128]; int f94; int f98; int f9C; int fA0; int fA4; int scissor_enable; int sx0; int sy0; int sx1; int sy1; int fBC; int fC0; int fC4; int fC8; int fCC; int fD0; int fD4; int near_plane; int far_plane; int depth_offset; int fragment_2x; int tfx; int tcc; int proj; int mapmode; int fF8; } GuCtx;
typedef struct GuState { int inited; int f4; int display_on; int fC; int f10; unsigned int edram; int list0; int list1; int f20; int psm; int frame_width; int f2C; int disp_buffer; int depth_buffer; int depth_width; int f3C; int f40; unsigned int states; struct GuCtx* ctx; GuCtx contexts[5]; } GuState;
extern GuState D_08AF2C84;
#define G D_08AF2C84
#define gu (G.ctx)
#define sendCommandi(cmd, argument) (*(gu->current++) = ((cmd) << 24) | (argument))
static inline void sendCommandf(int cmd, float argument){ union { float f; unsigned int i; } t; t.f = argument; sendCommandi(cmd, t.i >> 8); }
int guCheckStall(void);
typedef struct { void (*f0)(void); void (*f4)(void); void (*f8)(void); void (*fC)(int, void*, int); } Hooks; extern Hooks D_08AF31BC;
#define sc(c, cmd, a) (*((c)->current++) = ((cmd) << 24) | (a))
void sceGuDrawBuffer(int psm, void* fbp, int frame_width){
 int i;
 if (D_08AF31BC.fC) D_08AF31BC.fC(psm, fbp, frame_width);
 sendCommandi(210, psm);
 sendCommandi(157, (((((unsigned int)fbp) >> 24) & 0xf) << 16) | frame_width);
 sendCommandi(156, ((unsigned int)fbp) & 0xffffff);
 for (i = 0; i < 5; i++){ GuCtx* x = &G.contexts[i]; int w = G.f3C, h = G.f40; x->fA0 = w; x->fA4 = h; x->f9C = psm; }
 G.psm = psm; G.f2C = (int)fbp; G.frame_width = frame_width;
 if (!G.depth_buffer && G.f40) G.depth_buffer = (int)fbp + ((G.f40 * frame_width) << 2);
 if (!G.depth_width) G.depth_width = frame_width; }
