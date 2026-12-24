#include "game/particle.h"

#ifdef __cplusplus
extern "C" {
#endif

extern ParticlePool g_ParticlePool;
void Particle_Clear(Particle *);

static inline void SetId(Particle *e, short id)
{
    e->node = id;
}

Particle *ParticlePool_Take(int arg0)
{
    if (g_ParticlePool.count < g_ParticlePool.capacity) {
        int start = g_ParticlePool.last;
        int i = start;
        for (;;) {
            Particle *e = &g_ParticlePool.items[i];
            if (e->node < 0) {
                Particle_Clear(&g_ParticlePool.items[i]);
                int next = (i + 1) % g_ParticlePool.capacity;
                Particle *r = &g_ParticlePool.items[i];
                SetId(r, i);
                g_ParticlePool.count++;
                g_ParticlePool.last = next;
                return r;
            }
            i = (i + 1) % g_ParticlePool.capacity;
            if (i == start)
                break;
        }
    }
    return 0;
}
#ifdef __cplusplus
}
#endif
