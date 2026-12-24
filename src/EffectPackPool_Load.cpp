#include "game/effect_pack.h"
#include "game/effect_pack_funcs.h"
#include "game/effect_pack_pool_funcs.h"
#include "game/effect_system_funcs.h"
#include "game/effect_pack_pool_globals.h"

extern "C" {

static inline int Start(EffectPack *s, int t, int a, int b, int c)
{
    int r = EffectPack_Load(s, (void *)a, b, t, c);
    return r;
}

int EffectPackPool_Load(int a, int b, int c)
{
    int t = 0;
    int i;
    if (g_EffectPackPool.count < g_EffectPackPool.capacity) {
        t = EffectSystem_IsBattle();
        for (i = 0; i < g_EffectPackPool.capacity; i++) {
            EffectPack *s = &g_EffectPackPool.items[i];
            if (s->id)
                continue;
            if (Start(s, t, a, b, c)) {
                g_EffectPackPool.count++;
                return 1;
            }
            return 0;
        }
    }
    return 0;
}
}
