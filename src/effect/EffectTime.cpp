#include "game/effect_globals.h"
#include "game/effect_time_funcs.h"
#include "game/effect_type_funcs.h"
#include "game/particle_globals.h"

extern "C" {
extern int g_EffectTimeKind;
}

bool EffectType_TicksInPhase(int type, bool phase)
{
    bool result = false;
    if ((type == 3 || type == 0) && phase)
        result = true;
    else if ((type == 1 || type == 2) && !phase)
        result = true;
    return result;
}

void EffectTime_SetStep(float step)
{
    g_EffectStep = step;
}

float EffectTime_GetStep(void)
{
    return g_EffectStep;
}

void EffectTime_SetParticleStep(float step)
{
    g_ParticleStep = step;
}

float EffectTime_GetParticleStep(void)
{
    return g_ParticleStep;
}

void EffectTime_SetKind(int kind)
{
    g_EffectTimeKind = kind;
}

void EffectTime_SetTag(int tag)
{
    g_EffectTag = tag;
}

int EffectTime_GetTag(void)
{
    return g_EffectTag;
}
