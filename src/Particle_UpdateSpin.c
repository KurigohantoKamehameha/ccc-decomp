#include "game/particle.h"

void Particle_UpdateSpin(Particle *rotation)
{
    rotation->textureTime += rotation->textureStep;
    if (rotation->textureTime < -360.0f)
        rotation->textureTime += 360.0f;
    if (!(rotation->textureTime <= 360.0f))
        rotation->textureTime -= 360.0f;
}
