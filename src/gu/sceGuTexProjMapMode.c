#include "game/ref.h"

typedef struct GuCtx { REF(unsigned int) start; REF(unsigned int) stall; REF(unsigned int) current; char pad0[216]; int fragment_2x; int tfx; int tcc; int proj; int mapmode; char tail[0x200]; } GuCtx; extern REF(GuCtx) D_08AF2CCC;
#define gu D_08AF2CCC
static inline void sendCommandi(int cmd, int argument){ *(gu->current++) = (cmd << 24) | argument; }
static inline void sendCommandf(int cmd, float argument){ union { float f; unsigned int i; } t; t.f = argument; sendCommandi(cmd, t.i >> 8); }
void sceGuTexProjMapMode(int mode){ gu->proj = mode & 3; sendCommandi(192, ((mode & 3) << 8) | gu->mapmode); }
