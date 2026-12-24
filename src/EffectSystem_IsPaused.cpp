#include "game/effect_system_funcs.h"
#include "game/effect_system_globals.h"

int EffectSystem_IsPaused(void)
{
    return ((unsigned int)(g_EffectSystem & 0x40) >> 6);
}
