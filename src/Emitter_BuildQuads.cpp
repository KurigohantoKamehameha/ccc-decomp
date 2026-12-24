#include "game/particle.h"
#include "game/emitter.h"
#include "game/effect_heap_funcs.h"
#include "game/emitter_funcs.h"
#include "game/particle_funcs.h"
#include "game/particle_list_funcs.h"

extern "C" {
void Emitter_BuildQuads(Emitter *o)
{
    unsigned short i = 0;
    struct Particle *u;
    if (o->quads) {
        EffectHeap_Free(o->quads);
        o->quads = 0;
    }
    o->quads = EffectHeap_New(o->quadCount * 0x60);
    for (u = ParticleList_First(&o->particles); u; u = ParticleList_Next(&o->particles)) {
        if (u->flags & 8) {
            Particle_BuildQuad(u, o, i * 4);
            i++;
        }
    }
}
}
