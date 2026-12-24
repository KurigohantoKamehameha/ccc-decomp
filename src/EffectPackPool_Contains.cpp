#include "game/effect_pack.h"
#include "game/effect_pack_pool_funcs.h"

struct EffectPackView : EffectPack {
    int Valid() const
    {
        int r = id != 0;
        return r;
    }

    unsigned Is(int k) const { return k == id; }
};

struct List {
    EffectPackView *e;
    int n;
};

extern "C" List g_EffectPackPool;

int EffectPackPool_Contains(int id)
{
    int i;
    for (i = 0; i < g_EffectPackPool.n; i++) {
        if (g_EffectPackPool.e[i].Valid() && g_EffectPackPool.e[i].Is(id))
            return 1;
    }
    return 0;
}
