#include "game/particle_list.h"
#include "game/particle.h"
extern "C" Particle* ParticlePool_Get(int);
extern "C" void* ParticleList_First(ParticleList* p0){ if (p0->f6 < 0) { return 0; } Particle* r0 = ParticlePool_Get(p0->f6); p0->current = -1; p0->previous = p0->f6; p0->f4 = r0->next; return r0; }
