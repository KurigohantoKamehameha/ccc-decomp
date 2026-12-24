#include "game/particle.h"

extern "C" int ParticlePool_GetMatrix(int);
extern "C" int EffectModel_Draw(int);

extern "C" void Particle_DrawModel(Particle *p0)
{
    ParticlePool_GetMatrix(p0->node);
    if (((int)p0->model) == 0) {
        return;
    }
    EffectModel_Draw(((int)p0->model));
    return;
}
