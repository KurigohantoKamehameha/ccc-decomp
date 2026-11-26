/* 0x089978E8 — matches GCC 3.3.3 PSP build (tools/gcc33) -O2 -G0 -mabi=eabi -mlong32 -mgp32 -mno-abicalls -mips2 -mgas -msplit-addresses -mtune=r4000 -msingle-float -frename-registers. */
typedef struct GuCtx { unsigned int* start; unsigned int* stall; unsigned int* current; char pad0[4]; int f10; char pad1[128]; int f94; int f98; int f9C; int fA0; int fA4; int scissor_enable; int sx0; int sy0; int sx1; int sy1; int fBC; int fC0; int fC4; int fC8; int fCC; int fD0; int fD4; int near_plane; int far_plane; int depth_offset; int fragment_2x; int tfx; int tcc; int proj; int mapmode; int fF8; } GuCtx;
typedef struct GuState { char pad0[4]; int f4; int display_on; int fC; int f10; unsigned int edram; int list0; int list1; char pad1[4]; int psm; int frame_width; int f2C; int disp_buffer; int depth_buffer; int depth_width; int f3C; int f40; unsigned int states; struct GuCtx* ctx; GuCtx contexts[5]; } GuState;
extern GuState D_08AF2C84;
#define G D_08AF2C84
#define gu (G.ctx)
static inline void sendCommandi(int cmd, int argument){ *(gu->current++) = (cmd << 24) | argument; }
static inline void sendCommandf(int cmd, float argument){ union { float f; unsigned int i; } t; t.f = argument; sendCommandi(cmd, t.i >> 8); }
void guSetMatrix_internal(GuCtx* c, int type, const void* m){
 unsigned int* p;
 switch (type){
 case 0: p = c->current; __asm__ volatile(
 ".set push\n.set noreorder\n"
 "lui $8,0x3E00\n" "sw $8,0(%0)\n"
 "lui $8,0x3F00\n" "lui $9,0x3F00\n" "lui $10,0x3F00\n" "lui $11,0x3F00\n" 
 "lwr $8,1(%1)\n" "lwr $9,5(%1)\n" "lwr $10,9(%1)\n" "lwr $11,13(%1)\n" 
 "sw $8,4(%0)\n" "sw $9,8(%0)\n" "sw $10,12(%0)\n" "sw $11,16(%0)\n" 
 "lwr $8,17(%1)\n" "lwr $9,21(%1)\n" "lwr $10,25(%1)\n" "lwr $11,29(%1)\n" 
 "sw $8,20(%0)\n" "sw $9,24(%0)\n" "sw $10,28(%0)\n" "sw $11,32(%0)\n" 
 "lwr $8,33(%1)\n" "lwr $9,37(%1)\n" "lwr $10,41(%1)\n" "lwr $11,45(%1)\n" 
 "sw $8,36(%0)\n" "sw $9,40(%0)\n" "sw $10,44(%0)\n" "sw $11,48(%0)\n" 
 "lwr $8,49(%1)\n" "lwr $9,53(%1)\n" "lwr $10,57(%1)\n" "lwr $11,61(%1)\n" 
 "sw $8,52(%0)\n" "sw $9,56(%0)\n" "sw $10,60(%0)\n" "sw $11,64(%0)\n" 
 "addiu %0,%0,68\n"
 ".set pop\n" : "+r"(p) : "r"(m) : "$8", "$9", "$10", "$11", "memory"); c->current = p; break;
 case 1: p = c->current; __asm__ volatile(
 ".set push\n.set noreorder\n"
 "lui $8,0x3C00\n" "sw $8,0(%0)\n"
 "lui $8,0x3D00\n" "lui $9,0x3D00\n" "lui $10,0x3D00\n" 
 "lwr $8,1(%1)\n" "lwr $9,5(%1)\n" "lwr $10,9(%1)\n" 
 "sw $8,4(%0)\n" "sw $9,8(%0)\n" "sw $10,12(%0)\n" 
 "lwr $8,17(%1)\n" "lwr $9,21(%1)\n" "lwr $10,25(%1)\n" 
 "sw $8,16(%0)\n" "sw $9,20(%0)\n" "sw $10,24(%0)\n" 
 "lwr $8,33(%1)\n" "lwr $9,37(%1)\n" "lwr $10,41(%1)\n" 
 "sw $8,28(%0)\n" "sw $9,32(%0)\n" "sw $10,36(%0)\n" 
 "lwr $8,49(%1)\n" "lwr $9,53(%1)\n" "lwr $10,57(%1)\n" 
 "sw $8,40(%0)\n" "sw $9,44(%0)\n" "sw $10,48(%0)\n" 
 "addiu %0,%0,52\n"
 ".set pop\n" : "+r"(p) : "r"(m) : "$8", "$9", "$10", "$11", "memory"); c->current = p; break;
 case 2: p = c->current; __asm__ volatile(
 ".set push\n.set noreorder\n"
 "lui $8,0x3A00\n" "sw $8,0(%0)\n"
 "lui $8,0x3B00\n" "lui $9,0x3B00\n" "lui $10,0x3B00\n" 
 "lwr $8,1(%1)\n" "lwr $9,5(%1)\n" "lwr $10,9(%1)\n" 
 "sw $8,4(%0)\n" "sw $9,8(%0)\n" "sw $10,12(%0)\n" 
 "lwr $8,17(%1)\n" "lwr $9,21(%1)\n" "lwr $10,25(%1)\n" 
 "sw $8,16(%0)\n" "sw $9,20(%0)\n" "sw $10,24(%0)\n" 
 "lwr $8,33(%1)\n" "lwr $9,37(%1)\n" "lwr $10,41(%1)\n" 
 "sw $8,28(%0)\n" "sw $9,32(%0)\n" "sw $10,36(%0)\n" 
 "lwr $8,49(%1)\n" "lwr $9,53(%1)\n" "lwr $10,57(%1)\n" 
 "sw $8,40(%0)\n" "sw $9,44(%0)\n" "sw $10,48(%0)\n" 
 "addiu %0,%0,52\n"
 ".set pop\n" : "+r"(p) : "r"(m) : "$8", "$9", "$10", "$11", "memory"); c->current = p; break;
 case 3: p = c->current; __asm__ volatile(
 ".set push\n.set noreorder\n"
 "lui $8,0x4000\n" "sw $8,0(%0)\n"
 "lui $8,0x4100\n" "lui $9,0x4100\n" "lui $10,0x4100\n" 
 "lwr $8,1(%1)\n" "lwr $9,5(%1)\n" "lwr $10,9(%1)\n" 
 "sw $8,4(%0)\n" "sw $9,8(%0)\n" "sw $10,12(%0)\n" 
 "lwr $8,17(%1)\n" "lwr $9,21(%1)\n" "lwr $10,25(%1)\n" 
 "sw $8,16(%0)\n" "sw $9,20(%0)\n" "sw $10,24(%0)\n" 
 "lwr $8,33(%1)\n" "lwr $9,37(%1)\n" "lwr $10,41(%1)\n" 
 "sw $8,28(%0)\n" "sw $9,32(%0)\n" "sw $10,36(%0)\n" 
 "lwr $8,49(%1)\n" "lwr $9,53(%1)\n" "lwr $10,57(%1)\n" 
 "sw $8,40(%0)\n" "sw $9,44(%0)\n" "sw $10,48(%0)\n" 
 "addiu %0,%0,52\n"
 ".set pop\n" : "+r"(p) : "r"(m) : "$8", "$9", "$10", "$11", "memory"); c->current = p; break;
 } }
