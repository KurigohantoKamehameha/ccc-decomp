#include "game/particle_list.h"
#include "game/particle.h"

extern "C" {
struct Particle *ParticlePool_Get(int);

Particle *ParticleList_Next(ParticleList *particleList)
{
    struct Particle *r;
    if (particleList->nextIndex < 0)
        return 0;
    particleList->current = particleList->previous;
    particleList->previous = particleList->nextIndex;
    r = ParticlePool_Get(particleList->previous);
    particleList->nextIndex = r->next;
    return r;
}
}
