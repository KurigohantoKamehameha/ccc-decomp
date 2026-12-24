#include "game/emitter.h"
#include "game/effect_track.h"

extern "C" {
extern Emitter *EmitterPool_Get(int);
extern void EmitterPool_Free(int);

void EffectTrack_FreeEmitter(EffectTrack *o, int idx)
{
    int last = 1;
    int i;
    for (i = 0; i < 32; i++) {
        Emitter *e = EmitterPool_Get(o->emitterIds[i]);
        if (e && e->parentEmitter == o->emitterIds[idx]) {
            if (!e->particles.count) {
                EmitterPool_Free(o->emitterIds[i]);
                o->emitterIds[i] = -1;
                o->liveCount--;
            } else
                last = 0;
        }
    }
    if (last) {
        EmitterPool_Free(o->emitterIds[idx]);
        o->emitterIds[idx] = -1;
        if (o->liveCount > 0)
            o->liveCount--;
    }
}
}
