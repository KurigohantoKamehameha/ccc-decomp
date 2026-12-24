#include "game/vec.h"
#include "game/particle.h"
#include "game/emitter.h"
#include "game/effect_camera_funcs.h"
#include "game/effect_model_funcs.h"
#include "game/emitter_funcs.h"
#include "game/particle_funcs.h"
#include "game/particle_pool_funcs.h"
#include "game/vfpu_funcs.h"

extern "C" {
typedef struct D {
    unsigned char c[4];
} D;

int Particle_CheckVisibleModel(Particle *o, Emitter *e, Mat4 *m)
{
    if ((e->flags & 0x40) || (e->flags & 0x80)) {
        D *d = (D *)ParticlePool_GetColor(o->node);
        Mat4 w, v;
        Vfpu_Mat4Mul(&w, EffectCamera_GetView(&v), m);
        Emitter_ApplyDepthFade(e, w.m[14], &d->c[3]);
        if (d->c[3] == 0) {
            if (o->model)
                EffectModel_SetVisible((EffectModel *)o->model, 0);
            return 0;
        }
    }
    if (o->model)
        EffectModel_SetVisible((EffectModel *)o->model, (unsigned int)(o->flags & 8) >> 3);
    return 1;
}
}
