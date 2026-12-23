#include "game/effect_track.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct Mgr { EffectTrack *elems; int max; int count; int cursor; } Mgr;
extern Mgr D_08AF0CA8;
void EffectTrack_Clear(EffectTrack *);
static inline void SetId(EffectTrack *e, short id) { e->f48 = id; }
EffectTrack *EffectTrackPool_Take(void) {
    if (D_08AF0CA8.count < D_08AF0CA8.max) {
        int start = D_08AF0CA8.cursor; int i = start;
        for (;;) {
            EffectTrack *e = &D_08AF0CA8.elems[i];
            if (e->f48 < 0) {
                EffectTrack_Clear(&D_08AF0CA8.elems[i]);
                int next = (i + 1) % D_08AF0CA8.max;
                EffectTrack *r = &D_08AF0CA8.elems[i];
                SetId(r, i);
                D_08AF0CA8.count++;
                D_08AF0CA8.cursor = next;
                return r;
            }
            i = (i + 1) % D_08AF0CA8.max;
            if (i == start) break;
        }
    }
    return 0;
}
#ifdef __cplusplus
}
#endif
