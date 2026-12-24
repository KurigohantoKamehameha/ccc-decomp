#include "game/effect_time_funcs.h"

extern "C" float g_EffectStep;

float EffectTime_GetStep(void)
{
    return g_EffectStep;
}
