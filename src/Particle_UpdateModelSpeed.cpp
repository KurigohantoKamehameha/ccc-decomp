#include "game/particle.h"
#include "game/effect_model.h"
#include "game/particle_funcs.h"
#include "game/effect_time_funcs.h"

extern "C" {
void EffectModel_SetSpeed(struct EffectModel *, float, int);

void Particle_UpdateModelSpeed(Particle *o, Emitter *emitter)
{
    struct EffectModel *p = (EffectModel *)o->model;
    if (p) {
        int b = o->motionId;
        EffectModel_SetSpeed(p, EffectTime_GetParticleStep(), b);
    }
}
}
