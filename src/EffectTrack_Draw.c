#include "game/effect_track.h"

struct U { char p[0xA8]; int kind; char q[0xEA - 0xAC]; unsigned short particleCount; };
struct P { char p[8]; int tracks; char q[0x13C - 0xC]; float colorA; };

struct U *EmitterPool_Get(int); void Emitter_Draw(struct U *, int);
void EffectTrack_Draw(struct EffectTrack *o, struct P *p){ int i; for (i = 0; i < o->emitterCount; i++) { struct U *u = EmitterPool_Get(o->emitterIds[i]); if (!u) continue; if (u->particleCount == 0) continue; if (u->kind == 3) continue; if (p->colorA == 0.0f && u->kind != 5) continue; Emitter_Draw(u, p->tracks); } }
