#include "game/ref.h"

typedef struct GuCtx { REF(unsigned int) start; REF(unsigned int) stall; REF(unsigned int) current; int tail[60]; } GuCtx;
extern REF(GuCtx) D_08AF2CCC;
static inline void sendCommandi(GuCtx *gu, int cmd, int argument) { *(gu->current++) = (cmd << 24) | argument; }
static inline void sendCommandf(GuCtx *gu, int cmd, float argument) { union { float f; unsigned int i; } t; t.f = argument; sendCommandi(gu, cmd, t.i >> 8); }

void sceGuFog(float near, float far, unsigned int color)
{
    GuCtx *gu = D_08AF2CCC;
    float distance = far - near;
    float ratio;
    if (distance > 0.0f || distance < 0.0f)
        ratio = 1.0f / distance;
    else
        ratio = 0.0f;
    sendCommandi(gu, 0xCF, color & 0xFFFFFF);
    sendCommandf(gu, 0xCD, far);
    sendCommandf(gu, 0xCE, ratio);
}
