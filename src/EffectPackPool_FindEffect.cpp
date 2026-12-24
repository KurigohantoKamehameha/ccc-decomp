#include "game/effect_pack.h"

struct T {
    EffectPack *e;
    int n;
};

extern "C" T g_EffectPackPool;
extern "C" int EffectPack_FindEffect(EffectPack *, int);

extern "C" int EffectPackPool_FindEffect(EffectPack **out, int *res, int k)
{
    if (!out || !res)
        return 0;
    for (int i = 0; i < g_EffectPackPool.n; i++) {
        EffectPack *e = &g_EffectPackPool.e[i];
        bool used = e->id != 0;
        if (used) {
            *res = EffectPack_FindEffect(e, k);
            if (*res) {
                *out = &g_EffectPackPool.e[i];
                return 1;
            }
        }
    }
    return 0;
}
