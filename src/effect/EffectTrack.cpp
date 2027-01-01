#include "game/addr.h"
#include "game/effect_track.h"
#include "game/effect.h"
#include "game/effect_track_funcs.h"
#include "game/emitter.h"
#include "game/emitter_entry.h"
#include "game/emitter_funcs.h"
#include "game/emitter_pool_funcs.h"
#include "game/vfpu_funcs.h"

static inline short Get(struct EffectTrack *track, struct EmitterEntry *entry)
{
    short h = -1;
    if (entry->parentIndex >= 0)
        h = track->emitterIds[entry->parentIndex];
    return h;
}

void EffectTrack_CreateEmitters(EffectTrack *effectTrack, Addr data)
{
    int i = 0;
    EmitterEntry *entry = ((struct EmitterEntry *)AS_POINTER(effectTrack->data));
    if (entry) {
        while (entry->startTime < KEY_FRAME_END) {
            if (entry) {
                short parentId = Get(effectTrack, entry);
                short parent = parentId;
                int emitterId =
                    EmitterPool_New(data, entry, parent, i, (unsigned int)(effectTrack->flags & EFFECT_TRACK_LIT) >> 1);
                if (emitterId >= 0) {
                    effectTrack->emitterIds[i] = emitterId;
                    effectTrack->liveCount++;
                    effectTrack->emitterCount++;
                    if (entry->followMode && parentId >= 0) {
                        Emitter *emitter = (Emitter *)EmitterPool_Get(parent);
                        if (emitter)
                            emitter->flags |= EMITTER_FOLLOWED;
                    }
                }
            }
            entry++;
            i++;
        }
    }
    effectTrack->flags |= EFFECT_TRACK_STARTED;
}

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

void EffectTrack_UpdateEmitters(EffectTrack *effectTrack, float dt)
{
    int i;
    for (i = 0; i < 32; i++) {
        Emitter *emitter = (Emitter *)EmitterPool_Get(effectTrack->emitterIds[i]);
        if (emitter == 0)
            continue;
        if ((effectTrack->flags & EFFECT_TRACK_ENDING) && emitter->parentEmitter < 0) {
            emitter->flags &= ~EMITTER_ENDLESS;
            emitter->endTime = emitter->time;
            emitter->flags &= ~EMITTER_FIRST_UPDATE;
        }
        Emitter_Update(emitter, dt);
        if (emitter->flags & EMITTER_FINISHED)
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
    sceVfpuMemset((unsigned char *)effectTrack->emitterIds, -1, sizeof(effectTrack->emitterIds));
}

void EffectTrack_Setup(EffectTrack *effectTrack, Addr base, unsigned short *entry)
{
    effectTrack->startFrame = entry[0];
    Addr data = 0;
    if (entry[1])
        data = base + entry[1];
    effectTrack->data = data;
    effectTrack->flags = (effectTrack->flags & ~EFFECT_TRACK_LIT) | ((entry[2] & 1) << 1);
}

struct EffectTrackView {
    int data;
    short flags;
    unsigned short startFrame;
    short emitterIds[33];
    unsigned char liveCount;
};

int EffectTrack_Update(EffectTrackView *effectTrack, unsigned int frame, Addr data, float dt)
{
    if (frame >= effectTrack->startFrame) {
        if (!(effectTrack->flags & EFFECT_TRACK_STARTED)) {
            int j = 0;
            int i;
            int best;
            int minPriority;
            struct Emitter *emitter;
            short tmp;
            EffectTrack_CreateEmitters((EffectTrack *)effectTrack, data);
            for (i = 0; i < effectTrack->liveCount - 1; i++) {
                emitter = (Emitter *)EmitterPool_Get(effectTrack->emitterIds[i]);
                if (emitter) {
                    minPriority = emitter->priority;
                    best = i;
                    for (j = i + 1; j < effectTrack->liveCount; j++) {
                        struct Emitter *emitter = (Emitter *)EmitterPool_Get(effectTrack->emitterIds[j]);
                        if (emitter && emitter->priority < minPriority) {
                            minPriority = emitter->priority;
                            best = j;
                        }
                    }
                    tmp = effectTrack->emitterIds[i];
                    effectTrack->emitterIds[i] = effectTrack->emitterIds[best];
                    effectTrack->emitterIds[best] = tmp;
                }
            }
        }
        if (effectTrack->liveCount == 0)
            return 0;
        EffectTrack_UpdateEmitters((EffectTrack *)effectTrack, dt);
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
        if (emitter->kind == EMITTER_LIGHTS)
            continue;
        if (effect->color.w == 0.0f && emitter->kind != EMITTER_TRAILS)
            continue;
        Emitter_Draw(emitter, (Addr)effect->pack);
    }
}

float EffectTrack_GetMaxLife(void *trackArg)
{
    EffectTrack *track = (EffectTrack *)trackArg;
    float maxLife = 0.0f;
    int index;
    for (index = 0; index < 0x20; index++) {
        Addr emitter = EmitterPool_Get(track->emitterIds[index]);
        if (emitter != 0) {
            float life = Emitter_GetMaxLife((Emitter *)emitter);
            if (!(life <= maxLife))
                maxLife = life;
        }
    }
    return maxLife;
}
