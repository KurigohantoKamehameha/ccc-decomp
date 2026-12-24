#include "game/emitter.h"
#include "game/effect_track_funcs.h"
#include "game/emitter_pool_funcs.h"

extern "C" {
struct EffectTrackView {
    int data;
    short flags;
    unsigned short startFrame;
    short emitterIds[33];
    unsigned char liveCount;
};

int EffectTrack_Update(EffectTrackView *effectTrack, unsigned int a1, int v, float c)
{
    if (a1 >= effectTrack->startFrame) {
        if (!(effectTrack->flags & 1)) {
            int j = 0;
            int i;
            int best;
            int lo;
            struct Emitter *it;
            short t;
            EffectTrack_CreateEmitters((EffectTrack *)effectTrack, v);
            for (i = 0; i < effectTrack->liveCount - 1; i++) {
                it = (Emitter *)EmitterPool_Get(effectTrack->emitterIds[i]);
                if (it) {
                    lo = it->priority;
                    best = i;
                    for (j = i + 1; j < effectTrack->liveCount; j++) {
                        struct Emitter *it = (Emitter *)EmitterPool_Get(effectTrack->emitterIds[j]);
                        if (it && it->priority < lo) {
                            lo = it->priority;
                            best = j;
                        }
                    }
                    t = effectTrack->emitterIds[i];
                    effectTrack->emitterIds[i] = effectTrack->emitterIds[best];
                    effectTrack->emitterIds[best] = t;
                }
            }
        }
        if (effectTrack->liveCount == 0)
            return 0;
        EffectTrack_UpdateEmitters((EffectTrack *)effectTrack, c);
    }
    return 1;
}
}
