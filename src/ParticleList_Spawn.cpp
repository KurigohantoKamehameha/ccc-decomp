#include "game/particle.h"
#include "game/emitter.h"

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

void ParticleList_Spawn(struct S1 *s1, struct Arg1 *s0)
{
    int id = ParticlePool_New(s0);
    if (id < 0)
        return;
    ParticlePool_Get(id);
    if (s1->first >= 0) {
        struct Particle *x = ParticlePool_Get(s1->next);
        {
            short v = id;
            x->next = v;
        }

        s1->next = id;
    } else {
        s1->first = id;
        s1->next = id;
    }
    s1->count++;
    if (s0->emitter) {
        s0->emitter->flags2 |= 0x20;
    }
}
}
