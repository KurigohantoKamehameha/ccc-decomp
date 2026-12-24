#include "game/effect_screen_funcs.h"

extern "C" int sceGuTexFunc(int, int);
extern "C" int sceGuTexFilter(int, int);
extern "C" int sceGuTexMode(int, int, int, int);
extern "C" int sceGuTexImage(int, int, int, int, int);
extern "C" int sceGuScissor(int, int, int, int);

int EffectScreen_SetShownTexture(int p0, int p1, int p2)
{
    int r0 = (int)EffectScreen_GetShownBuffer();
    sceGuTexFunc(0, 0);
    sceGuTexFilter(0x1, 0x1);
    sceGuTexMode(0x1, 0, 0, 0);
    sceGuTexImage(0, p0, p1, p2, r0);
    int r5 = sceGuScissor(0, 0, 0x1E0, 0x110);
    return r5;
}
