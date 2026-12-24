#include "game/particle.h"
#include "game/particle_funcs.h"
#include "game/random_funcs.h"

extern "C" {
void Particle_InitBurst(Particle *o, void *arg1)
{
    o->textureTime = Random_FloatSigned() * 360.0f;
    o->textureStep = Random_Sign() * 3.0f;
    o->distortU = Random_Float01();
    o->distortV = Random_Float01();
}
}
