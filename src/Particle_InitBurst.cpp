#include "game/particle.h"

extern "C" {
float Random_FloatSigned(struct Particle *);
float Random_Sign(void);
float Random_Float01(void);

void Particle_InitBurst(Particle *o, void *arg1)
{
    o->textureTime = Random_FloatSigned(o) * 360.0f;
    o->textureStep = Random_Sign() * 3.0f;
    o->distortU = Random_Float01();
    o->distortV = Random_Float01();
}
}
