#include "game/effect_track.h"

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

X *EmitterPool_Get(int);
void Emitter_Update(X *, float);
void EffectTrack_FreeEmitter(EffectTrack *, int);

void EffectTrack_UpdateEmitters(EffectTrack *effectTrack, float t)
{
    int i;
    for (i = 0; i < 32; i++) {
        X *x = EmitterPool_Get(effectTrack->emitterIds[i]);
        if (x == 0)
            continue;
        if ((effectTrack->flags & 4) && x->parentEmitter < 0) {
            x->b1 = 0;
            x->endTime = x->time;
            x->b0 = 0;
        }
        Emitter_Update(x, t);
        if (x->b2)
            EffectTrack_FreeEmitter(effectTrack, i);
    }
}
}
