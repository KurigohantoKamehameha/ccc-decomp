#include "game/effect_pack.h"
#include "game/effect_pack_funcs.h"
#include "game/effect_pack_pool_funcs.h"

extern "C" {
struct G {
    struct EffectPack *arr;
    int n;
};
extern struct G g_EffectPackPool;

void EffectPackPool_PrepareModels(int arg0, int arg1, int arg2, int arg3)
{
    int i;
    for (i = 0; i < g_EffectPackPool.n; i++) {
        struct EffectPack *e = &g_EffectPackPool.arr[i];
        if (e->id)
            EffectPack_PrepareModels(e);
    }
}
}
