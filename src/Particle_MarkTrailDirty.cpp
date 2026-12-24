#include "game/particle.h"
struct Emitter;

extern "C" void Trail_MarkDirty(void *);

extern "C" void Particle_MarkTrailDirty(Particle *s, Emitter *emitter)
{
    Trail_MarkDirty(s->model);
}
