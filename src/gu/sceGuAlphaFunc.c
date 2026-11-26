/* 0x089974C4 — matches Sony psp-gcc 1.7.1 (GCC 3.3.3) -O2 -G0 -frename-registers. */
typedef struct GuCtx { unsigned int* start; unsigned int* stall; unsigned int* current; char tail[0x200]; } GuCtx; extern GuCtx* D_08AF2CCC;
#define gu D_08AF2CCC
static inline void sendCommandi(int cmd, int argument){ *(gu->current++) = (cmd << 24) | argument; }
static inline void sendCommandf(int cmd, float argument){ union { float f; unsigned int i; } t; t.f = argument; sendCommandi(cmd, t.i >> 8); }
void sceGuAlphaFunc(int a, int value, int mask){ sendCommandi(219, (((mask & 0xff) << 16) | ((value & 0xff) << 8)) | a); }
