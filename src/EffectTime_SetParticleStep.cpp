#include "game/effect_time_funcs.h"

extern "C" float g_ParticleStep;

void EffectTime_SetParticleStep(float x)
{
    g_ParticleStep = x;
}
