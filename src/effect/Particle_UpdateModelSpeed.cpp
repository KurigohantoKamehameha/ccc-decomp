#include "game/particle.h"
#include "game/effect_model.h"
#include "game/particle_funcs.h"
#include "game/effect_time_funcs.h"

extern "C" {
void EffectModel_SetSpeed(struct EffectModel *, float, int);

void Particle_UpdateModelSpeed(Particle *particle, Emitter *emitter)
{
    struct EffectModel *model = (EffectModel *)particle->model;
    if (model) {
        int motionId = particle->motionId;
        EffectModel_SetSpeed(model, EffectTime_GetParticleStep(), motionId);
    }
}
}
