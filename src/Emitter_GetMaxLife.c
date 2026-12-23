#include "game/emitter.h"

typedef struct E { char p[0x1B4]; float v; } E;

extern E *ParticleList_First(void *);
extern E *ParticleList_Next(void *);

float Emitter_GetMaxLife(Emitter *o)
{
    float m = 0.0f;
    if (o) {
        void *l = ((char *)&o->particles);
        E *e;
        for (e = ParticleList_First(l); e; e = ParticleList_Next(l)) {
            if (!(e->v <= m)) m = e->v;
        }
    }
    return m;
}
