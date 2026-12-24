#include "game/particle.h"
#include "game/emitter.h"

extern "C" {
void EffectHeap_Free(void *);
void *EffectHeap_New(int);
struct Particle *ParticleList_First(void *);
struct Particle *ParticleList_Next(void *);
void Particle_BuildQuad(struct Particle *, struct Emitter *, int);

void Emitter_BuildQuads(struct Emitter *o)
{
    unsigned short i = 0;
    struct Particle *u;
    if (o->quads) {
        EffectHeap_Free(o->quads);
        o->quads = 0;
    }
    o->quads = EffectHeap_New(o->quadCount * 0x60);
    for (u = ParticleList_First(((char *)&o->particles)); u; u = ParticleList_Next(((char *)&o->particles))) {
        if (u->flags & 8) {
            Particle_BuildQuad(u, o, i * 4);
            i++;
        }
    }
}
}
