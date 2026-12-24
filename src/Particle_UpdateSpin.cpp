#include "game/particle.h"
struct Emitter;

extern "C" {
void Particle_UpdateSpin(Particle *rotation, Emitter *emitter)
{
    rotation->textureTime += rotation->textureStep;
    if (rotation->textureTime < -360.0f)
        rotation->textureTime += 360.0f;
    if (!(rotation->textureTime <= 360.0f))
        rotation->textureTime -= 360.0f;
}
}
