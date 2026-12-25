#include "game/effect_screen_funcs.h"
#include "game/psp_funcs.h"

extern "C" {
extern int g_EffectWorkBuffer;

void EffectScreen_SetWorkTexture(unsigned int param_1, unsigned int param_2)
{
    if (g_EffectWorkBuffer != 0) {
        sceGuTexFunc(0, 0);
        sceGuTexFilter(1, 1);
        sceGuTexMode(1, 0, 0, 0);
        sceGuTexImage(0, param_1, param_2, param_1, (const void *)g_EffectWorkBuffer);
        sceGuScissor(0, 0, 0x1e0, 0x110);
    }
    return;
}
}
