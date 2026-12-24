#include "game/effect_pack.h"
#include "game/effect_pack_pool_funcs.h"
#include "game/effect_pack_pool_globals.h"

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

int EffectPackPool_Contains(int id)
{
    int i;
    for (i = 0; i < ((List *)&g_EffectPackPool)->n; i++) {
        if (((List *)&g_EffectPackPool)->e[i].Valid() && ((List *)&g_EffectPackPool)->e[i].Is(id))
            return 1;
    }
    return 0;
}
