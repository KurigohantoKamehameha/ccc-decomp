#include "game/emitter.h"
#include "game/effect_track.h"
#include "game/effect_track_funcs.h"
#include "game/emitter_pool_funcs.h"

extern "C" {
void EffectTrack_FreeEmitter(EffectTrack *effectTrack, int idx)
{
    int last = 1;
    int i;
    for (i = 0; i < 32; i++) {
        Emitter *e = (Emitter *)EmitterPool_Get(effectTrack->emitterIds[i]);
        if (e && e->parentEmitter == effectTrack->emitterIds[idx]) {
            if (!e->particles.count) {
                EmitterPool_Free(effectTrack->emitterIds[i]);
                effectTrack->emitterIds[i] = -1;
                effectTrack->liveCount--;
            } else
                last = 0;
        }
    }
    if (last) {
        EmitterPool_Free(effectTrack->emitterIds[idx]);
        effectTrack->emitterIds[idx] = -1;
        if (effectTrack->liveCount > 0)
            effectTrack->liveCount--;
    }
}
}
