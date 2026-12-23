#include "game/effect_track.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct Mgr { EffectTrack *elems; int max; int count; int cursor; } Mgr;
extern Mgr g_EffectTrackPool;
void EffectTrack_Clear(EffectTrack *);
static inline void SetId(EffectTrack *e, short id) { e->f48 = id; }
EffectTrack *EffectTrackPool_Take(void) {
    if (g_EffectTrackPool.count < g_EffectTrackPool.max) {
        int start = g_EffectTrackPool.cursor; int i = start;
        for (;;) {
            EffectTrack *e = &g_EffectTrackPool.elems[i];
            if (e->f48 < 0) {
                EffectTrack_Clear(&g_EffectTrackPool.elems[i]);
                int next = (i + 1) % g_EffectTrackPool.max;
                EffectTrack *r = &g_EffectTrackPool.elems[i];
                SetId(r, i);
                g_EffectTrackPool.count++;
                g_EffectTrackPool.cursor = next;
                return r;
            }
            i = (i + 1) % g_EffectTrackPool.max;
            if (i == start) break;
        }
    }
    return 0;
}
#ifdef __cplusplus
}
#endif
