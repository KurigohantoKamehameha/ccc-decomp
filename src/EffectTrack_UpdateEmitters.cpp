#include "game/effect_track.h"
#include "game/effect_track_funcs.h"
#include "game/emitter_funcs.h"
#include "game/emitter_pool_funcs.h"

extern "C" {
typedef struct X {
    char pad[0xC8];
    float endTime;
    float time;
    char pad2[4];
    char b0 : 1, b1 : 1, b2 : 1;
    char pad3[5];
    short parentEmitter;
} X;

void EffectTrack_UpdateEmitters(EffectTrack *effectTrack, float t)
{
    int i;
    for (i = 0; i < 32; i++) {
        X *x = (X *)EmitterPool_Get(effectTrack->emitterIds[i]);
        if (x == 0)
            continue;
        if ((effectTrack->flags & 4) && x->parentEmitter < 0) {
            x->b1 = 0;
            x->endTime = x->time;
            x->b0 = 0;
        }
        Emitter_Update((Emitter *)x, t);
        if (x->b2)
            EffectTrack_FreeEmitter(effectTrack, i);
    }
}
}
