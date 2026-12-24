#include "game/particle.h"
#include "game/effect.h"
#include "game/effect_pack_funcs.h"
#include "game/effect_model_funcs.h"
#include "game/particle_funcs.h"

extern "C" {
struct Effect *EffectContext_GetEffect(void);

void Particle_InitModel(Particle *o, void *arg1)
{
    int s;
    void *p;
    o->state |= 4;
    s = (int)(EffectContext_GetEffect()->tracks);
    p = o->model = (void *)EffectPack_CloneModel(s, o->texture);
    if (p) {
        EffectModel_ClearVisible((EffectModel *)p);
        if (o->previousTexture >= 0)
            o->motionId = Particle_InitModelStub(s, o->texture);
    }
}
}
