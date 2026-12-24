#include "game/effect_context_funcs.h"

extern "C" {
extern char g_EffectContext;

void *EffectContext_GetRotY(void)
{
    return (&g_EffectContext) - -0xC0;
}
}
