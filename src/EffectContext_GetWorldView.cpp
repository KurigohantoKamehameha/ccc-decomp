#include "game/effect_context_funcs.h"

extern "C" {
extern unsigned char g_EffectContext;

void *EffectContext_GetWorldView(void)
{
    return (&g_EffectContext) + 0x40;
}
}
