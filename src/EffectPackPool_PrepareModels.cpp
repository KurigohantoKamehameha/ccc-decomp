#include "game/effect_pack.h"
#include "game/effect_pack_funcs.h"
#include "game/effect_pack_pool_funcs.h"
#include "game/effect_pack_pool_globals.h"

extern "C" {

void EffectPackPool_PrepareModels(void)
{
    int i;
    for (i = 0; i < g_EffectPackPool.capacity; i++) {
        struct EffectPack *e = &g_EffectPackPool.items[i];
        if (e->id)
            EffectPack_PrepareModels(e);
    }
}
}
