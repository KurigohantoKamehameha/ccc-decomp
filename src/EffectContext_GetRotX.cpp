#include "game/effect_context_funcs.h"

extern "C" {
extern unsigned char g_EffectContext;

void *EffectContext_GetRotX(void)
{
    return 0x80 + (&g_EffectContext);
}
}
