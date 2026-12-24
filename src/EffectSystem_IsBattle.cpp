#include "game/effect_system_funcs.h"

extern "C" int g_EffectSystem;

int EffectSystem_IsBattle(void)
{
    return ((unsigned int)(g_EffectSystem & 0x8) >> 3);
}
