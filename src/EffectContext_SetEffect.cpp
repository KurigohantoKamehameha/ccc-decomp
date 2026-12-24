#include "game/effect_context_funcs.h"

struct S1;

struct S1 {
    char pad0[0x100];
    int effect;
};

extern "C" S1 g_EffectContext;

void EffectContext_SetEffect(int p0)
{
    g_EffectContext.effect = p0;
}
