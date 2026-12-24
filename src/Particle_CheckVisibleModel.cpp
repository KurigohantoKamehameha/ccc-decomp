#include "game/funcs.h"
#include "game/protos.h"
#include "game/vec.h"
#include "game/particle.h"
#include "game/emitter.h"

extern "C" {
typedef struct D {
    unsigned char c[4];
} D;

D *ParticlePool_GetColor(short);
Mat4 *EffectCamera_GetView(Mat4 *);
void Emitter_ApplyDepthFade(Emitter *, float, unsigned char *);
void EffectModel_SetVisible(void *, unsigned char);

int Particle_CheckVisibleModel(Particle *o, Emitter *e, Mat4 *m)
{
    if ((e->flags & 0x40) || (e->flags & 0x80)) {
        D *d = ParticlePool_GetColor(o->node);
        Mat4 w, v;
        Vfpu_Mat4Mul(&w, EffectCamera_GetView(&v), m);
        Emitter_ApplyDepthFade(e, w.m[14], &d->c[3]);
        if (d->c[3] == 0) {
            if (o->model)
                EffectModel_SetVisible(o->model, 0);
            return 0;
        }
    }
    if (o->model)
        EffectModel_SetVisible(o->model, (unsigned int)(o->flags & 8) >> 3);
    return 1;
}
}
