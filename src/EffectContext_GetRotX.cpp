#include "game/effect_context_funcs.h"
#include "game/effect_context_globals.h"

extern "C" {

void *EffectContext_GetRotX(void)
{
    return 0x80 + (((unsigned char *)&g_EffectContext));
}
}
