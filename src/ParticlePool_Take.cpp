#include "game/particle.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct Mgr { Particle *elems; int max; int count; int cursor; } Mgr;
extern Mgr g_ParticlePool;
void Particle_Clear(Particle *);
static inline void SetId(Particle *e, short id) { e->node = id; }
Particle *ParticlePool_Take(void) {
    if (g_ParticlePool.count < g_ParticlePool.max) {
        int start = g_ParticlePool.cursor; int i = start;
        for (;;) {
            Particle *e = &g_ParticlePool.elems[i];
            if (e->node < 0) {
                Particle_Clear(&g_ParticlePool.elems[i]);
                int next = (i + 1) % g_ParticlePool.max;
                Particle *r = &g_ParticlePool.elems[i];
                SetId(r, i);
                g_ParticlePool.count++;
                g_ParticlePool.cursor = next;
                return r;
            }
            i = (i + 1) % g_ParticlePool.max;
            if (i == start) break;
        }
    }
    return 0;
}
#ifdef __cplusplus
}
#endif
