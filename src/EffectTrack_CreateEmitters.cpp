#include "game/effect_track.h"
#include "game/emitter.h"
extern "C" {

struct E { unsigned short startTime; short endTime, dataOffset; signed char parentIndex, hidesParent; short p[3]; };


int EmitterPool_New(int, struct E *, int, unsigned char, int);
struct Emitter *EmitterPool_Get(int);
static inline int Get(struct EffectTrack *o, struct E *e){ int h = -1; if (e->parentIndex >= 0) h = o->emitterIds[e->parentIndex]; return h; }
void EffectTrack_CreateEmitters(struct EffectTrack *o, int a){ int i = 0; E *e = ((struct E *)o->data); if (e) { while (e->startTime < 0x4000) { if (e) { int h = Get(o, e); int g = h; int r = EmitterPool_New(a, e, g, i, (unsigned int)(o->flags & 2) >> 1); if (r >= 0) { o->emitterIds[i] = r; o->liveCount++; o->emitterCount++; if (e->hidesParent && h >= 0) { Emitter *p = EmitterPool_Get(g); if (p) p->flags |= 8; } } } e++; i++; } } o->flags |= 1; }

}
