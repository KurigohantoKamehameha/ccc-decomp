#include "game/particle.h"
#include "game/effect.h"
struct Effect *EffectContext_GetEffect(void);
void *EffectPack_CloneModel(int, int);
void EffectModel_ClearVisible(void *);
int Particle_InitModelStub(int, int);

void Particle_InitModel(struct Particle *o)
{
    int s;
    void *p;
    o->state |= 4;
    s = EffectContext_GetEffect()->tracks;
    p = o->model = EffectPack_CloneModel(s, o->texture);
    if (p) {
        EffectModel_ClearVisible(p);
        if (o->previousTexture >= 0)
            o->motionId = Particle_InitModelStub(s, o->texture);
    }
}
