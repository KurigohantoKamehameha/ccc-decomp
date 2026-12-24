#include "game/effect_track.h"
#include "game/effect_track_funcs.h"
#include "game/effect_track_pool_funcs.h"
#include "game/effect_track_pool_globals.h"

#ifdef __cplusplus
extern "C" {
#endif

static inline void SetId(EffectTrack *e, short id)
{
    e->id = id;
}

EffectTrack *EffectTrackPool_Take(void)
{
    if (g_EffectTrackPool.count < g_EffectTrackPool.capacity) {
        int start = g_EffectTrackPool.last;
        int i = start;
        for (;;) {
            EffectTrack *e = &g_EffectTrackPool.items[i];
            if (e->id < 0) {
                EffectTrack_Clear(&g_EffectTrackPool.items[i]);
                int next = (i + 1) % g_EffectTrackPool.capacity;
                EffectTrack *r = &g_EffectTrackPool.items[i];
                SetId(r, i);
                g_EffectTrackPool.count++;
                g_EffectTrackPool.last = next;
                return r;
            }
            i = (i + 1) % g_EffectTrackPool.capacity;
            if (i == start)
                break;
        }
    }
    return 0;
}
#ifdef __cplusplus
}
#endif
