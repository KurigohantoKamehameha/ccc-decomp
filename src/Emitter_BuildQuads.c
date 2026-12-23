struct U { char p[0x23D]; signed char f23D; };
struct O { char p[0xE0]; char fE0[0xC]; void *fEC; unsigned short fF0; };
void EffectHeap_Free(void *); void *EffectHeap_New(int); struct U *ParticleList_First(void *); struct U *ParticleList_Next(void *); void Particle_BuildQuad(struct U *, struct O *, int);
void Emitter_BuildQuads(struct O *o){ unsigned short i = 0; struct U *u; if (o->fEC) { EffectHeap_Free(o->fEC); o->fEC = 0; } o->fEC = EffectHeap_New(o->fF0 * 0x60); for (u = ParticleList_First(o->fE0); u; u = ParticleList_Next(o->fE0)) { if (u->f23D & 8) { Particle_BuildQuad(u, o, i * 4); i++; } } }
