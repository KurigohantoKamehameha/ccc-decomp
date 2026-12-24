#include "game/particle.h"
#include "game/particle_pool_funcs.h"

template <class T> struct V {
    T v;

    V(T x) : v(x) {}
};

extern "C" int Particle_Setup(Particle *, int);

int ParticlePool_New(int k)
{
    V<int> h(k);
    Particle *p = ParticlePool_Take(h.v);
    int kk = h.v;
    if (p) {
        if (Particle_Setup(p, kk))
            return p->node;
        ParticlePool_FreeParticle(p);
    }
    return -1;
}
