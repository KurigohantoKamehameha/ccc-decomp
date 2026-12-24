#include "game/particle_list.h"
#include "game/particle.h"
#include "game/particle_list_funcs.h"
#include "game/particle_pool_funcs.h"

Particle *ParticleList_First(ParticleList *particleList)
{
    if (particleList->first < 0) {
        return 0;
    }
    Particle *r0 = (Particle *)ParticlePool_Get(particleList->first);
    particleList->current = -1;
    particleList->previous = particleList->first;
    particleList->nextIndex = r0->next;
    return r0;
}
