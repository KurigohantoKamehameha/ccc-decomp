#include "game/effect_track.h"
#include "game/emitter.h"
#include "game/emitter_entry.h"
#include "game/effect_track_funcs.h"
extern "C" {
int EmitterPool_New(int, struct EmitterEntry *, int, unsigned char, int);
struct Emitter *EmitterPool_Get(int);

static inline int Get(struct EffectTrack *o, struct EmitterEntry *e)
{
    int h = -1;
    if (e->parentIndex >= 0)
        h = o->emitterIds[e->parentIndex];
    return h;
}

void EffectTrack_CreateEmitters(EffectTrack *effectTrack, int a)
{
    int i = 0;
    EmitterEntry *e = ((struct EmitterEntry *)effectTrack->data);
    if (e) {
        while (e->startTime < 0x4000) {
            if (e) {
                int h = Get(effectTrack, e);
                int g = h;
                int r = EmitterPool_New(a, e, g, i, (unsigned int)(effectTrack->flags & 2) >> 1);
                if (r >= 0) {
                    effectTrack->emitterIds[i] = r;
                    effectTrack->liveCount++;
                    effectTrack->emitterCount++;
                    if (e->hidesParent && h >= 0) {
                        Emitter *p = EmitterPool_Get(g);
                        if (p)
                            p->flags |= 8;
                    }
                }
            }
            e++;
            i++;
        }
    }
    effectTrack->flags |= 1;
}
}
