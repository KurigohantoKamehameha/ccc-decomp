#include "game/effect_time_funcs.h"

extern "C" float g_ParticleStep;

float EffectTime_GetParticleStep(void)
{
    return g_ParticleStep;
}
