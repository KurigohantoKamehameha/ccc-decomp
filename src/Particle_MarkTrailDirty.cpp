#include "game/particle.h"

extern "C" void Trail_MarkDirty(void *);

extern "C" void Particle_MarkTrailDirty(Particle *s)
{
    Trail_MarkDirty(s->model);
}
