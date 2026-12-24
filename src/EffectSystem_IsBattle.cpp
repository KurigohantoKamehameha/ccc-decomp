#include "game/effect_system_funcs.h"
#include "game/effect_system_globals.h"

int EffectSystem_IsBattle(void)
{
    return ((unsigned int)(g_EffectSystem & 0x8) >> 3);
}
