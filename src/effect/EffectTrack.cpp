#include "game/effect_track.h"
#include "game/effect.h"
#include "game/effect_track_funcs.h"
#include "game/emitter.h"
#include "game/emitter_funcs.h"
#include "game/emitter_pool_funcs.h"
#include "game/vfpu_funcs.h"

void EffectTrack_FreeEmitter(EffectTrack *effectTrack, int idx)
{
    int last = 1;
    int i;
    for (i = 0; i < 32; i++) {
        Emitter *emitter = (Emitter *)EmitterPool_Get(effectTrack->emitterIds[i]);
        if (emitter && emitter->parentEmitter == effectTrack->emitterIds[idx]) {
            if (!emitter->particles.count) {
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

void EffectTrack_Clear(EffectTrack *effectTrack)
{
    effectTrack->data = 0;
    effectTrack->flags = 0;
    effectTrack->startFrame = 0;
    effectTrack->id = -1;
    effectTrack->liveCount = 0;
    effectTrack->emitterCount = 0;
    sceVfpuMemset((unsigned char *)((char *)effectTrack + 8), -1, 0x40);
}

struct W {
    int data;
    unsigned short created : 1;
    unsigned short f1 : 1;
    unsigned short rest : 14;
    unsigned short startFrame;
};

void EffectTrack_Setup(EffectTrack *effectTrack, int base, unsigned short *p)
{
    ((W *)effectTrack)->startFrame = p[0];
    int o = 0;
    if (p[1])
        o = base + p[1];
    ((W *)effectTrack)->data = o;
    ((W *)effectTrack)->f1 = p[2] & 1;
}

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

void EffectTrack_Draw(EffectTrack *effectTrack, Effect *effect)
{
    int i;
    for (i = 0; i < effectTrack->emitterCount; i++) {
        Emitter *emitter = (Emitter *)EmitterPool_Get(effectTrack->emitterIds[i]);
        if (!emitter)
            continue;
        if (emitter->particles.count == 0)
            continue;
        if (emitter->kind == 3)
            continue;
        if (effect->color.w == 0.0f && emitter->kind != 5)
            continue;
        Emitter_Draw(emitter, (int)effect->tracks);
    }
}
