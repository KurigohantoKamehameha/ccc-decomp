#include "game/particle.h"
#include "game/effect.h"

extern "C" {
struct Effect *EffectContext_GetEffect(void);
void *EffectPack_CloneModel(int, int);
void EffectModel_ClearVisible(void *);
int Particle_InitModelStub(int, int);

void Particle_InitModel(Particle *o, void *arg1)
{
    int s;
    void *p;
    o->state |= 4;
    s = (int)(EffectContext_GetEffect()->tracks);
    p = o->model = EffectPack_CloneModel(s, o->texture);
    if (p) {
        EffectModel_ClearVisible(p);
        if (o->previousTexture >= 0)
            o->motionId = Particle_InitModelStub(s, o->texture);
    }
}
}
