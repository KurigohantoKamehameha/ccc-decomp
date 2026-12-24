#include "game/effect_context_funcs.h"

extern "C" char g_EffectContext[];

void *EffectContext_GetInverseView(void)
{
    return g_EffectContext;
}
