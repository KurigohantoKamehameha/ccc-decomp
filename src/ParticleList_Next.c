#include "game/particle_list.h"
#include "game/particle.h"
struct Particle *ParticlePool_Get(int);
struct Particle *ParticleList_Next(struct ParticleList *p){ struct Particle *r; if (p->f4 < 0) return 0; p->current = p->previous; p->previous = p->f4; r = ParticlePool_Get(p->previous); p->f4 = r->next; return r; }
