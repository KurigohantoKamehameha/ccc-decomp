#include "game/particle.h"
#include "game/particle_pool_funcs.h"
#include "game/particle_pool_globals.h"
#include "game/slot_funcs.h"

template <class T> struct R {
    T *p;

    R(T *q) : p(q) {}
};

void ParticlePool_FreeParticle(Particle *particle)
{
    int index = particle->node;
    R<ParticlePool> holder(&g_ParticlePool);
    g_ParticlePool.last = index;
    Slot_ClearNoFail_089498A8((Item *)(g_ParticlePool.items + index));
    if (holder.p->count > 0)
        holder.p->count--;
}
