#include "game/effect_track.h"
#include "game/emitter.h"
#include "game/emitter_entry.h"
#include "game/effect_track_funcs.h"
extern "C" {
int EmitterPool_New(int, struct EmitterEntry *, int, unsigned char, int);
struct Emitter *EmitterPool_Get(int);

static inline int Get(struct EffectTrack *track, struct EmitterEntry *entry)
{
    int h = -1;
    if (entry->parentIndex >= 0)
        h = track->emitterIds[entry->parentIndex];
    return h;
}

void EffectTrack_CreateEmitters(EffectTrack *effectTrack, int a)
{
    int i = 0;
    EmitterEntry *entry = ((struct EmitterEntry *)effectTrack->data);
    if (entry) {
        while (entry->startTime < 0x4000) {
            if (entry) {
                int h = Get(effectTrack, entry);
                int g = h;
                int r = EmitterPool_New(a, entry, g, i, (unsigned int)(effectTrack->flags & 2) >> 1);
                if (r >= 0) {
                    effectTrack->emitterIds[i] = r;
                    effectTrack->liveCount++;
                    effectTrack->emitterCount++;
                    if (entry->hidesParent && h >= 0) {
                        Emitter *emitter = EmitterPool_Get(g);
                        if (emitter)
                            emitter->flags |= 8;
                    }
                }
            }
            entry++;
            i++;
        }
    }
    effectTrack->flags |= 1;
}
}
