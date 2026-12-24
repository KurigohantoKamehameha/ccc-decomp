#include "game/effect_context_funcs.h"
#include "game/effect_context_globals.h"

extern "C" {

void *EffectContext_GetWorldView(void)
{
    return (((unsigned char *)&g_EffectContext)) + 0x40;
}
}
