#include "game/effect_follow_funcs.h"

extern "C" int g_EffectFollowTarget;

void EffectFollow_SetTarget(int x)
{
    g_EffectFollowTarget = x;
}
