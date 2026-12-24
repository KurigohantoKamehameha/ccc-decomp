#include "game/effect_screen_funcs.h"
#include "game/effect_globals.h"

void EffectScreen_SetWorkBuffer(int x)
{
    (*(int *)g_EffectWorkBuffer) = x;
}
