#include "game/particle.h"

struct O { char p[0xE0]; char fE0[0xC]; void *fEC; unsigned short fF0; };
void EffectHeap_Free(void *); void *EffectHeap_New(int); struct Particle *ParticleList_First(void *); struct Particle *ParticleList_Next(void *); void Particle_BuildQuad(struct Particle *, struct O *, int);
void Emitter_BuildQuads(struct O *o){ unsigned short i = 0; struct Particle *u; if (o->fEC) { EffectHeap_Free(o->fEC); o->fEC = 0; } o->fEC = EffectHeap_New(o->fF0 * 0x60); for (u = ParticleList_First(o->fE0); u; u = ParticleList_Next(o->fE0)) { if (u->flags & 8) { Particle_BuildQuad(u, o, i * 4); i++; } } }
