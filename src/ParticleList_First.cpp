#include "game/particle_list.h"
#include "game/particle.h"
extern "C" Particle *ParticlePool_Get(int);

extern "C" Particle *ParticleList_First(ParticleList *particleList)
{
    if (particleList->first < 0) {
        return 0;
    }
    Particle *r0 = ParticlePool_Get(particleList->first);
    particleList->current = -1;
    particleList->previous = particleList->first;
    particleList->nextIndex = r0->next;
    return r0;
}
