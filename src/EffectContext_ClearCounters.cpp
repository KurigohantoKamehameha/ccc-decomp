#include "game/effect_context_funcs.h"

struct S1;

struct S1 {
    char pad0[0x1C8];
    int f1C8;
    int f1CC;
    int f1D0;
};

extern "C" S1 g_EffectContext;

void EffectContext_ClearCounters(void)
{
    g_EffectContext.f1C8 = 0;
    g_EffectContext.f1CC = 0;
    g_EffectContext.f1D0 = 0;
}
