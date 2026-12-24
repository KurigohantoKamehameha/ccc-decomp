#include "game/particle.h"
#include "game/effect_model.h"

extern "C" {
float EffectTime_GetParticleStep(struct Particle *);
void EffectModel_SetSpeed(struct EffectModel *, float, int);

void Particle_UpdateModelSpeed(struct Particle *o)
{
    struct EffectModel *p = (EffectModel *)o->model;
    if (p) {
        int b = o->motionId;
        EffectModel_SetSpeed(p, EffectTime_GetParticleStep(o), b);
    }
}
}
