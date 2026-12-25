#include "game/particle.h"
#include "game/effect.h"
#include "game/effect_context_funcs.h"
#include "game/effect_pack_funcs.h"
#include "game/effect_model_funcs.h"
#include "game/particle_funcs.h"

extern "C" {
void Particle_InitModel(Particle *particle, void *arg1)
{
    int pack;
    void *model;
    particle->state |= 4;
    pack = (int)(((Effect *)EffectContext_GetEffect())->tracks);
    model = particle->model = (void *)EffectPack_CloneModel(pack, particle->texture);
    if (model) {
        EffectModel_ClearVisible((EffectModel *)model);
        if (particle->previousTexture >= 0)
            particle->motionId = Particle_InitModelStub(pack, particle->texture);
    }
}
}
