#include "game/effect_time_funcs.h"

extern "C" float g_EffectStep;

void EffectTime_SetStep(float x)
{
    g_EffectStep = x;
}
