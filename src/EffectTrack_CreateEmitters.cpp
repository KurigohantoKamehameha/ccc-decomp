#include "game/effect_track.h"

extern "C" {

struct E { unsigned short id; short f2, f4; signed char f6, f7; short p[3]; };

struct P { char p[0xD4]; signed char fD4; };
int EmitterPool_New(int, struct E *, int, unsigned char, int);
struct P *EmitterPool_Get(int);
struct R1 { int v; R1(int x) : v(x) {} };
static inline int Get(struct EffectTrack *o, struct E *e){ int h = -1; if (e->f6 >= 0) h = o->emitterIds[e->f6]; return h; }
void EffectTrack_CreateEmitters(struct EffectTrack *o, int a){ int i = 0; E *e = ((struct E *)o->f0); if (e) { while (e->id < 0x4000) { if (e) { int h = Get(o, e); int g = h; int r = EmitterPool_New(a, e, g, i, (unsigned int)(o->f4 & 2) >> 1); if (r >= 0) { o->emitterIds[i] = r; o->f4A++; o->f4B++; if (e->f7 && h >= 0) { P *p = EmitterPool_Get(g); if (p) p->fD4 |= 8; } } } e++; i++; } } o->f4 |= 1; }

}
