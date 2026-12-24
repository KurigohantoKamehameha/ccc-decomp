#include "game/particle_pool_funcs.h"
#include "game/slot_funcs.h"

template <class T> struct R {
    T *p;

    R(T *q) : p(q) {}
};

struct Ent {
    char pad[0x250];
};

struct G {
    Ent *list;
    int count;
    int busy;
    int cur;
};

struct O {
    char pad[0x23E];
    short slot;
};

extern "C" G g_ParticlePool;

void ParticlePool_FreeParticle(Particle *particle)
{
    O *o = (O *)particle;
    int i = o->slot;
    R<G> r(&g_ParticlePool);
    g_ParticlePool.cur = i;
    Slot_ClearNoFail_089498A8((Item *)(g_ParticlePool.list + i));
    if (r.p->busy > 0)
        r.p->busy--;
}
