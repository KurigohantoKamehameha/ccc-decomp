#include "game/effect_screen_funcs.h"

extern "C" int g_EffectWorkBuffer;

void EffectScreen_SetWorkBuffer(int x)
{
    g_EffectWorkBuffer = x;
}
