#include "game/effect_follow_funcs.h"

extern "C" int g_EffectFollowTarget;

void EffectFollow_ClearTarget(void)
{
    g_EffectFollowTarget = 0;
}
