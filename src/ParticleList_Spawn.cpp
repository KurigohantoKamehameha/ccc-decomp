#include "game/particle.h"
#include "game/emitter.h"
struct ParticleSpawn;

extern "C" {
struct Arg1 {
    struct Emitter *emitter;
};

struct S1 {
    char pad[6];
    short first;
    short next;
    unsigned short count;
};

int ParticlePool_New(struct Arg1 *);
struct Particle *ParticlePool_Get(int);

void ParticleList_Spawn(void *s1, ParticleSpawn *particleSpawn)
{
    int id = ParticlePool_New((Arg1 *)particleSpawn);
    if (id < 0)
        return;
    ParticlePool_Get(id);
    if (((S1 *)s1)->first >= 0) {
        struct Particle *x = ParticlePool_Get(((S1 *)s1)->next);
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
}
