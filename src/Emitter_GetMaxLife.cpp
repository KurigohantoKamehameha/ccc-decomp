#include "game/emitter.h"
#include "game/particle.h"
#include "game/emitter_funcs.h"
#include "game/particle_list_funcs.h"

extern "C" {
float Emitter_GetMaxLife(Emitter *o)
{
    float m = 0.0f;
    if (o) {
        void *l = ((char *)&o->particles);
        Particle *e;
        for (e = ParticleList_First((ParticleList *)l); e; e = ParticleList_Next((ParticleList *)l)) {
            if (!(e->life <= m))
                m = e->life;
        }
    }
    return m;
}
}
