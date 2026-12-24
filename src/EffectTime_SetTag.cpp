#include "game/effect_time_funcs.h"

extern "C" int g_EffectTag;

void EffectTime_SetTag(int x)
{
    g_EffectTag = x;
}
