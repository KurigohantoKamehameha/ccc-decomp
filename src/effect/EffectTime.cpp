#include "game/effect_globals.h"
#include "game/effect_time_funcs.h"
#include "game/particle_globals.h"

extern "C" {
extern int D_08AEFED8;
}

void EffectTime_SetStep(float x)
{
    g_EffectStep = x;
}

float EffectTime_GetStep(void)
{
    return g_EffectStep;
}

void EffectTime_SetParticleStep(float x)
{
    g_ParticleStep = x;
}

float EffectTime_GetParticleStep(void)
{
    return g_ParticleStep;
}

void EffectTime_SetKind(int x)
{
    D_08AEFED8 = x;
}

void EffectTime_SetTag(int x)
{
    g_EffectTag = x;
}

int EffectTime_GetTag(void)
{
    return g_EffectTag;
}
