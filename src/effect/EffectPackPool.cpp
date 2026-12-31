#include "game/ref.h"
#include "game/addr.h"
#include "game/effect_pack.h"
#include "game/effect_pack_funcs.h"
#include "game/effect_pack_pool_funcs.h"
#include "game/effect_pack_pool_globals.h"
#include "game/effect_system_funcs.h"

char *EffectPackPool_Init(char *base, int capacity)
{
    int i;
    char *end;
    base = (char *)(((Addr)base + 0x1F) & ~0x1F);
    end = base + capacity * 0x24;
    g_EffectPackPool.items = (struct EffectPack *)base;
    g_EffectPackPool.capacity = capacity;
    g_EffectPackPool.count = 0;
    for (i = 0; i < capacity; i++)
        EffectPack_Clear(&g_EffectPackPool.items[i]);
    return end;
}

struct EffectPackView : EffectPack {
    int Valid() const
    {
        int r = id != 0;
        return r;
    }

    unsigned Is(Addr k) const { return k == id; }
};

struct List {
    REF(EffectPackView) e;
    int n;
};

int EffectPackPool_Contains(Addr id)
{
    int i;
    for (i = 0; i < ((List *)&g_EffectPackPool)->n; i++) {
        if (((List *)&g_EffectPackPool)->e[i].Valid() && ((List *)&g_EffectPackPool)->e[i].Is(id))
            return 1;
    }
    return 0;
}

int EffectPackPool_FindEffect(EffectPack **out, int *outEffect, Addr name)
{
    if (!out || !outEffect)
        return 0;
    for (int i = 0; i < g_EffectPackPool.capacity; i++) {
        EffectPack *pack = &g_EffectPackPool.items[i];
        bool used = pack->id != 0;
        if (used) {
            *outEffect = EffectPack_FindEffect(pack, (const char *)name);
            if (*outEffect) {
                *out = &g_EffectPackPool.items[i];
                return 1;
            }
        }
    }
    return 0;
}

static inline int Start(EffectPack *pack, int t, Addr a, int b, int c)
{
    int r = EffectPack_Load(pack, (void *)a, b, t, c);
    return r;
}

int EffectPackPool_Load(Addr data, int b1, int tagged)
{
    int isBattle = 0;
    int i;
    if (g_EffectPackPool.count < g_EffectPackPool.capacity) {
        isBattle = EffectSystem_IsBattle();
        for (i = 0; i < g_EffectPackPool.capacity; i++) {
            EffectPack *pack = &g_EffectPackPool.items[i];
            if (pack->id)
                continue;
            if (Start(pack, isBattle, data, b1, tagged)) {
                g_EffectPackPool.count++;
                return 1;
            }
            return 0;
        }
    }
    return 0;
}

void EffectPackPool_PrepareModels(void)
{
    int i;
    for (i = 0; i < g_EffectPackPool.capacity; i++) {
        struct EffectPack *pack = &g_EffectPackPool.items[i];
        if (pack->id)
            EffectPack_PrepareModels(pack);
    }
}
