#include "game/effect_context_funcs.h"
#include "game/effect_context_globals.h"

extern "C" {

void *EffectContext_GetRotY(void)
{
    return (((char *)&g_EffectContext)) - -0xC0;
}
}
