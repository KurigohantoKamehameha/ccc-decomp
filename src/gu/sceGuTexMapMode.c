/* 0x089971E4 — matches Sony psp-gcc 1.7.1 (GCC 3.3.3) -O2 -G0 -frename-registers. */
typedef struct GuCtx { unsigned int* start; unsigned int* stall; unsigned int* current; char pad0[216]; int fragment_2x; int tfx; int tcc; int proj; int mapmode; char tail[0x200]; } GuCtx; extern GuCtx* D_08AF2CCC;
#define gu D_08AF2CCC
static inline void sendCommandi(int cmd, int argument){ *(gu->current++) = (cmd << 24) | argument; }
static inline void sendCommandf(int cmd, float argument){ union { float f; unsigned int i; } t; t.f = argument; sendCommandi(cmd, t.i >> 8); }
void sceGuTexMapMode(int mode, unsigned int a1, unsigned int a2){ gu->mapmode = mode & 3; sendCommandi(192, (gu->proj << 8) | (mode & 3)); sendCommandi(193, (a2 << 8) | a1); }
