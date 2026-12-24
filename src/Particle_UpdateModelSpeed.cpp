#include "game/particle.h"
#include "game/effect_model.h"
struct Emitter;

extern "C" {
float EffectTime_GetParticleStep(struct Particle *);
void EffectModel_SetSpeed(struct EffectModel *, float, int);

void Particle_UpdateModelSpeed(Particle *o, Emitter *emitter)
{
    struct EffectModel *p = (EffectModel *)o->model;
    if (p) {
        int b = o->motionId;
        EffectModel_SetSpeed(p, EffectTime_GetParticleStep(o), b);
    }
}
}
