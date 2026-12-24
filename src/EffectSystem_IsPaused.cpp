#include "game/effect_system_funcs.h"

extern "C" int g_EffectSystem;

int EffectSystem_IsPaused(void)
{
    return ((unsigned int)(g_EffectSystem & 0x40) >> 6);
}
