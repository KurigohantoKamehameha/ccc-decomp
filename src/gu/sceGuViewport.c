#include "game/ref.h"

typedef struct GuCtx { REF(unsigned int) start; REF(unsigned int) stall; REF(unsigned int) current; int tail[60]; } GuCtx;
extern REF(GuCtx) D_08AF2CCC;
static inline void sendCommandi(int cmd, int argument) { *(D_08AF2CCC->current++) = (cmd << 24) | argument; }
static inline void sendCommandf(int cmd, float argument) { union { float f; unsigned int i; } t; t.f = argument; sendCommandi(cmd, t.i >> 8); }

void sceGuViewport(int x, int y, int width, int height)
{
    sendCommandf(0x42, width * 0.5f);
    sendCommandf(0x43, height * -0.5f);
    sendCommandf(0x45, x);
    sendCommandf(0x46, y);
}
