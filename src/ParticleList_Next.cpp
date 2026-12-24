#include "game/particle_list.h"
#include "game/particle.h"

extern "C" {
struct Particle *ParticlePool_Get(int);

struct Particle *ParticleList_Next(struct ParticleList *p)
{
    struct Particle *r;
    if (p->nextIndex < 0)
        return 0;
    p->current = p->previous;
    p->previous = p->nextIndex;
    r = ParticlePool_Get(p->previous);
    p->nextIndex = r->next;
    return r;
}
}
