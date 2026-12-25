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

extern void ParticleList_Free(int a)
{
    ParticleList_FreeAll((void *)a);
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

void ParticleList_Spawn(void *s1, ParticleSpawn *particleSpawn)
{
    int id = ParticlePool_New((int)((Arg1 *)particleSpawn));
    if (id < 0)
        return;
    ParticlePool_Get(id);
    if (((S1 *)s1)->first >= 0) {
        struct Particle *x = (Particle *)ParticlePool_Get(((S1 *)s1)->next);
        {
            short v = id;
            x->next = v;
        }

        ((S1 *)s1)->next = id;
    } else {
        ((S1 *)s1)->first = id;
        ((S1 *)s1)->next = id;
    }
    ((S1 *)s1)->count++;
    if (((Arg1 *)particleSpawn)->emitter) {
        ((Arg1 *)particleSpawn)->emitter->flags2 |= 0x20;
    }
}

void ParticleList_FreeAll(void *arg0)
{
    short var_s1;
    int new_var;
    short var_s2;
    var_s1 = *((short *)(((signed char *)arg0) + 6));
    if (var_s1 >= 0) {
        var_s2 = var_s1;
        do {
            new_var = (int)var_s2;
            var_s1 = *((short *)(((signed char *)ParticlePool_Get((int)var_s1)) + 0x240));
            ParticlePool_Free(new_var);
            var_s2 = var_s1;
        } while (var_s1 >= 0);
    }
    *((short *)(((signed char *)arg0) + 6)) = -1;
    *((short *)(((signed char *)arg0) + 8)) = -1;
    *((short *)(((signed char *)arg0) + 0xA)) = 0;
}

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

void ParticleList_RemoveCurrent(ParticleListView *s)
{
    if (s == 0)
        return;
    ParticleList_RemoveCurrentStub(s->previous);
    if (s->previous == s->next)
        s->next = s->current;
    if (s->current >= 0) {
        ParticleView *a = (ParticleView *)ParticlePool_Get(s->current);
        ParticleView *b = (ParticleView *)ParticlePool_Get(s->previous);
        a->Set(b->Get());
        s->nextIndex = b->next;
        ParticlePool_Free(s->previous);
        s->previous = s->current;
    } else {
        ParticleView *b = (ParticleView *)ParticlePool_Get(s->previous);
        s->first = s->nextIndex = b->next;
        ParticlePool_Free(s->previous);
        s->previous = -1;
    }
    if (s->count > 0)
        s->count--;
}

void ParticleList_RemoveCurrentStub(int arg0)
{
}
