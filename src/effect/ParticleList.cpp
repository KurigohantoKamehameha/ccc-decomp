#include "game/particle_list.h"
#include "game/emitter.h"
#include "game/particle.h"
#include "game/particle_list_funcs.h"
#include "game/particle_pool_funcs.h"

void ParticleList_Init(ParticleList *particleList)
{
    particleList->first = -1;
    particleList->next = -1;
    particleList->count = 0;
}

void ParticleList_Free(int particleList)
{
    ParticleList_FreeAll((void *)particleList);
}

struct Arg1 {
    struct Emitter *emitter;
};

struct S1 {
    char pad[6];
    short first;
    short next;
    unsigned short count;
};

void ParticleList_Spawn(void *particleList, ParticleSpawn *particleSpawn)
{
    int nodeId = ParticlePool_New((int)((Arg1 *)particleSpawn));
    if (nodeId < 0)
        return;
    ParticlePool_Get(nodeId);
    if (((S1 *)particleList)->first >= 0) {
        struct Particle *particle = (Particle *)ParticlePool_Get(((S1 *)particleList)->next);
        {
            short v = nodeId;
            particle->next = v;
        }

        ((S1 *)particleList)->next = nodeId;
    } else {
        ((S1 *)particleList)->first = nodeId;
        ((S1 *)particleList)->next = nodeId;
    }
    ((S1 *)particleList)->count++;
    if (((Arg1 *)particleSpawn)->emitter) {
        ((Arg1 *)particleSpawn)->emitter->flags2 |= 0x20;
    }
}

void ParticleList_FreeAll(void *particleList)
{
    short next;
    int index;
    short cur;
    next = *((short *)(((signed char *)particleList) + 6));
    if (next >= 0) {
        cur = next;
        do {
            index = (int)cur;
            next = *((short *)(((signed char *)ParticlePool_Get((int)next)) + 0x240));
            ParticlePool_Free(index);
            cur = next;
        } while (next >= 0);
    }
    *((short *)(((signed char *)particleList) + 6)) = -1;
    *((short *)(((signed char *)particleList) + 8)) = -1;
    *((short *)(((signed char *)particleList) + 0xA)) = 0;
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
    struct Particle *particle;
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
