#include "game/effect_system_funcs.h"
#include "game/effect_system_globals.h"

void EffectSystem_SetPaused(int p0)
{
    g_EffectSystem = ((g_EffectSystem & -65) | ((p0 & 0x1) << 6));
}
