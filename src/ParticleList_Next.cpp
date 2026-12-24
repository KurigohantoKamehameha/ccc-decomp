#include "game/particle_list.h"
#include "game/particle.h"
#include "game/particle_list_funcs.h"
#include "game/particle_pool_funcs.h"

extern "C" {
Particle *ParticleList_Next(ParticleList *particleList)
{
    struct Particle *r;
    if (particleList->nextIndex < 0)
        return 0;
    particleList->current = particleList->previous;
    particleList->previous = particleList->nextIndex;
    r = (Particle *)ParticlePool_Get(particleList->previous);
    particleList->nextIndex = r->next;
    return r;
}
}
