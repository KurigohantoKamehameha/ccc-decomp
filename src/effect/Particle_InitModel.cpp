#include "game/particle.h"
#include "game/effect.h"
#include "game/effect_context_funcs.h"
#include "game/effect_pack_funcs.h"
#include "game/effect_model_funcs.h"
#include "game/particle_funcs.h"

extern "C" {
void Particle_InitModel(Particle *particle, void *arg1)
{
    int s;
    void *p;
    particle->state |= 4;
    s = (int)(((Effect *)EffectContext_GetEffect())->tracks);
    p = particle->model = (void *)EffectPack_CloneModel(s, particle->texture);
    if (p) {
        EffectModel_ClearVisible((EffectModel *)p);
        if (particle->previousTexture >= 0)
            particle->motionId = Particle_InitModelStub(s, particle->texture);
    }
}
}
