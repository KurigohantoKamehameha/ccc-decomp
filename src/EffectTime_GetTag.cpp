#include "game/effect_time_funcs.h"

extern "C" int g_EffectTag;

int EffectTime_GetTag(void)
{
    return g_EffectTag;
}
