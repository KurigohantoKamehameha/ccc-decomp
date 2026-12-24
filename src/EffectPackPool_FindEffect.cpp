#include "game/effect_pack.h"
#include "game/effect_pack_funcs.h"
#include "game/effect_pack_pool_funcs.h"
#include "game/effect_pack_pool_globals.h"

int EffectPackPool_FindEffect(EffectPack **out, int *res, int k)
{
    if (!out || !res)
        return 0;
    for (int i = 0; i < g_EffectPackPool.capacity; i++) {
        EffectPack *e = &g_EffectPackPool.items[i];
        bool used = e->id != 0;
        if (used) {
            *res = EffectPack_FindEffect(e, (const char *)k);
            if (*res) {
                *out = &g_EffectPackPool.items[i];
                return 1;
            }
        }
    }
    return 0;
}
