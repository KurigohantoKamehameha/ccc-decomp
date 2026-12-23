#include "game/particle.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct Mgr { Particle *elems; int max; int count; int cursor; } Mgr;
extern Mgr D_08AF08E8;
void Particle_Clear(Particle *);
static inline void SetId(Particle *e, short id) { e->node = id; }
Particle *ParticlePool_Take(void) {
    if (D_08AF08E8.count < D_08AF08E8.max) {
        int start = D_08AF08E8.cursor; int i = start;
        for (;;) {
            Particle *e = &D_08AF08E8.elems[i];
            if (e->node < 0) {
                Particle_Clear(&D_08AF08E8.elems[i]);
                int next = (i + 1) % D_08AF08E8.max;
                Particle *r = &D_08AF08E8.elems[i];
                SetId(r, i);
                D_08AF08E8.count++;
                D_08AF08E8.cursor = next;
                return r;
            }
            i = (i + 1) % D_08AF08E8.max;
            if (i == start) break;
        }
    }
    return 0;
}
#ifdef __cplusplus
}
#endif
