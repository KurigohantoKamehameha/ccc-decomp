#include "game/addr.h"
#include "game/particle_list.h"
#include "game/emitter.h"
#include "game/particle.h"
#include "game/particle_list_funcs.h"
#include "game/particle_pool_funcs.h"
#include "game/particle_spawn.h"

void ParticleList_Init(ParticleList *particleList)
{
    particleList->first = -1;
    particleList->next = -1;
    particleList->count = 0;
}

void ParticleList_Free(Addr particleList)
{
    ParticleList_FreeAll((void *)particleList);
}

void ParticleList_Spawn(void *particleList, ParticleSpawn *particleSpawn)
{
    int nodeId = ParticlePool_New((Addr)particleSpawn);
    if (nodeId < 0)
        return;
    ParticlePool_Get(nodeId);
    if (((ParticleList *)particleList)->first >= 0) {
        Particle *particle = (Particle *)ParticlePool_Get(((ParticleList *)particleList)->next);
        {
            short v = nodeId;
            particle->next = v;
        }
        ((ParticleList *)particleList)->next = nodeId;
    } else {
        ((ParticleList *)particleList)->first = nodeId;
        ((ParticleList *)particleList)->next = nodeId;
    }
    ((ParticleList *)particleList)->count++;
    if (particleSpawn->emitter) {
        particleSpawn->emitter->flags2 |= EMITTER_HAS_SPAWNED;
    }
}

void ParticleList_FreeAll(void *particleList)
{
    short next;
    int index;
    short cur;
    next = ((ParticleList *)particleList)->first;
    if (next >= 0) {
        cur = next;
        do {
            index = (int)cur;
            next = ((Particle *)ParticlePool_Get((int)next))->next;
            ParticlePool_Free(index);
            cur = next;
        } while (next >= 0);
    }
    ((ParticleList *)particleList)->first = -1;
    ((ParticleList *)particleList)->next = -1;
    ((ParticleList *)particleList)->count = 0;
}

Particle *ParticleList_First(ParticleList *particleList)
{
    if (particleList->first < 0) {
        return 0;
    }
    Particle *particle = (Particle *)ParticlePool_Get(particleList->first);
    particleList->current = -1;
    particleList->previous = particleList->first;
    particleList->nextIndex = particle->next;
    return particle;
}

Particle *ParticleList_Next(ParticleList *particleList)
{
    Particle *particle;
    if (particleList->nextIndex < 0)
        return 0;
    particleList->current = particleList->previous;
    particleList->previous = particleList->nextIndex;
    particle = (Particle *)ParticlePool_Get(particleList->previous);
    particleList->nextIndex = particle->next;
    return particle;
}

struct ParticleView : Particle {
    short Get() { return next; }

    void Set(short v) { next = v; }
};

struct ParticleListView {
    short current;
    short previous;
    short nextIndex;
    short first;
    short next;
    unsigned short count;
};

void ParticleList_RemoveCurrent(ParticleListView *particleList)
{
    if (particleList == 0)
        return;
    ParticleList_RemoveCurrentStub(particleList->previous);
    if (particleList->previous == particleList->next)
        particleList->next = particleList->current;
    if (particleList->current >= 0) {
        ParticleView *particle = (ParticleView *)ParticlePool_Get(particleList->current);
        ParticleView *current = (ParticleView *)ParticlePool_Get(particleList->previous);
        particle->Set(current->Get());
        particleList->nextIndex = current->next;
        ParticlePool_Free(particleList->previous);
        particleList->previous = particleList->current;
    } else {
        ParticleView *particle = (ParticleView *)ParticlePool_Get(particleList->previous);
        particleList->first = particleList->nextIndex = particle->next;
        ParticlePool_Free(particleList->previous);
        particleList->previous = -1;
    }
    if (particleList->count > 0)
        particleList->count--;
}

void ParticleList_RemoveCurrentStub(int arg0)
{
}
