#include "game/effect_context_funcs.h"
#include "game/effect_context_globals.h"

void *EffectContext_GetInverseView(void)
{
    return ((char *)&g_EffectContext);
}
