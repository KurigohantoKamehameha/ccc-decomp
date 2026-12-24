#include "game/effect_pack.h"

extern "C" {
struct G {
    struct EffectPack *arr;
    int n;
};
extern struct G g_EffectPackPool;
void EffectPack_PrepareModels(struct EffectPack *);

void EffectPackPool_PrepareModels(void)
{
    int i;
    for (i = 0; i < g_EffectPackPool.n; i++) {
        struct EffectPack *e = &g_EffectPackPool.arr[i];
        if (e->id)
            EffectPack_PrepareModels(e);
    }
}
}
