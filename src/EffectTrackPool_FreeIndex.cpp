#include "game/effect_track.h"
#include "game/effect_track_pool_funcs.h"
#include "game/effect_track_pool_globals.h"

typedef struct Item {
    int f[19];
} Item;

#ifdef __cplusplus
extern "C" {
#endif
void func_08955060_Fail(Item *);

void EffectTrackPool_FreeIndex(int i)
{
    if (i >= 0 && i < g_EffectTrackPool.capacity) {
        g_EffectTrackPool.last = i;
        func_08955060_Fail((Item *)&g_EffectTrackPool.items[i]);
        if (g_EffectTrackPool.count > 0)
            g_EffectTrackPool.count--;
    }
}
#ifdef __cplusplus
}
#endif
