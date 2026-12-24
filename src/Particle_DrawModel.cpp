#include "game/particle.h"
#include "game/effect_model_funcs.h"
#include "game/particle_funcs.h"
#include "game/particle_pool_funcs.h"

void Particle_DrawModel(Particle *p0, Emitter *emitter, int arg2)
{
    ParticlePool_GetMatrix(p0->node);
    if (((int)p0->model) == 0) {
        return;
    }
    EffectModel_Draw((EffectModel *)p0->model);
    return;
}
