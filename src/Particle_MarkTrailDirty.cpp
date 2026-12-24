#include "game/particle.h"
#include "game/particle_funcs.h"
#include "game/trail_funcs.h"

void Particle_MarkTrailDirty(Particle *s, Emitter *emitter)
{
    Trail_MarkDirty((Trail *)s->model);
}
