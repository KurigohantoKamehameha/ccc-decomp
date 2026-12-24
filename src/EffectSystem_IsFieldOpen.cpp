#include "game/effect_system_funcs.h"

extern "C" int g_EffectSystem;

int EffectSystem_IsFieldOpen(void)
{
    return ((unsigned int)(g_EffectSystem & 0x4) >> 2);
}
