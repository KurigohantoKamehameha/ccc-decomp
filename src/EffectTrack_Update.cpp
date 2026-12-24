#include "game/emitter.h"

extern "C" {
struct S {
    int data;
    short flags;
    unsigned short startFrame;
    short emitterIds[33];
    unsigned char liveCount;
};

void EffectTrack_CreateEmitters(struct S *, int);
struct Emitter *EmitterPool_Get(short);
int EffectTrack_UpdateEmitters(struct S *, float);

int EffectTrack_Update(struct S *s, unsigned int a1, int v, float c)
{
    if (a1 >= s->startFrame) {
        if (!(s->flags & 1)) {
            int j = 0;
            int i;
            int best;
            int lo;
            struct Emitter *it;
            short t;
            EffectTrack_CreateEmitters(s, v);
            for (i = 0; i < s->liveCount - 1; i++) {
                it = EmitterPool_Get(s->emitterIds[i]);
                if (it) {
                    lo = it->priority;
                    best = i;
                    for (j = i + 1; j < s->liveCount; j++) {
                        struct Emitter *it = EmitterPool_Get(s->emitterIds[j]);
                        if (it && it->priority < lo) {
                            lo = it->priority;
                            best = j;
                        }
                    }
                    t = s->emitterIds[i];
                    s->emitterIds[i] = s->emitterIds[best];
                    s->emitterIds[best] = t;
                }
            }
        }
        if (s->liveCount == 0)
            return 0;
        EffectTrack_UpdateEmitters(s, c);
    }
    return 1;
}
}
