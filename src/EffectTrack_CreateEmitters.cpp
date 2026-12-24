#include "game/effect_track.h"
#include "game/emitter.h"
#include "game/emitter_entry.h"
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

void EffectTrack_CreateEmitters(struct EffectTrack *o, int a)
{
    int i = 0;
    EmitterEntry *e = ((struct EmitterEntry *)o->data);
    if (e) {
        while (e->startTime < 0x4000) {
            if (e) {
                int h = Get(o, e);
                int g = h;
                int r = EmitterPool_New(a, e, g, i, (unsigned int)(o->flags & 2) >> 1);
                if (r >= 0) {
                    o->emitterIds[i] = r;
                    o->liveCount++;
                    o->emitterCount++;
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
    o->flags |= 1;
}
}
