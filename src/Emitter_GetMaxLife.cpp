#include "game/emitter.h"
#include "game/particle.h"

extern "C" {
extern Particle *ParticleList_First(void *);
extern Particle *ParticleList_Next(void *);

float Emitter_GetMaxLife(Emitter *o)
{
    float m = 0.0f;
    if (o) {
        void *l = ((char *)&o->particles);
        Particle *e;
        for (e = ParticleList_First(l); e; e = ParticleList_Next(l)) {
            if (!(e->life <= m))
                m = e->life;
        }
    }
    return m;
}
}
