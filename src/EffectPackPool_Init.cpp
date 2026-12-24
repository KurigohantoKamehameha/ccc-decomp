#include "game/effect_pack.h"
#include "game/effect_pack_funcs.h"
#include "game/effect_pack_pool_funcs.h"

extern "C" {
extern struct EffectPackPool g_EffectPackPool;

char *EffectPackPool_Init(char *base, int n)
{
    int i;
    char *end;
    base = (char *)(((int)base + 0x1F) & ~0x1F);
    end = base + n * 0x24;
    g_EffectPackPool.items = (struct EffectPack *)base;
    g_EffectPackPool.capacity = n;
    g_EffectPackPool.count = 0;
    for (i = 0; i < n; i++)
        EffectPack_Clear(&g_EffectPackPool.items[i]);
    return end;
}
}
