#include "game/particle.h"

template <class T> struct V {
    T v;

    V(T x) : v(x) {}
};

extern "C" Particle *ParticlePool_Take(int);
extern "C" int Particle_Setup(Particle *, int);
extern "C" void ParticlePool_FreeParticle(Particle *);

extern "C" int ParticlePool_New(int k)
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
