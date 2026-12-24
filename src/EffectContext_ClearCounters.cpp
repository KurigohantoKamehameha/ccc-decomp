#include "game/effect_context_funcs.h"
#include "game/effect_context_globals.h"

void EffectContext_ClearCounters(void)
{
    g_EffectContext.counterA = 0;
    g_EffectContext.counterB = 0;
    g_EffectContext.counterC = 0;
}
