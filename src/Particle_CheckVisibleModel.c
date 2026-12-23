#include "game/funcs.h"
#include "game/protos.h"
#include "game/vec.h"

typedef struct E { char p[0xD4]; signed char flags; } E;
typedef struct D { unsigned char c[4]; } D;
typedef struct O { char p[0x1A4]; void *spr; char q[0x23D - 0x1A8]; signed char f23D; short f23E; } O;
D *ParticlePool_GetColor(short);
Mat4 *EffectCamera_GetView(Mat4 *);
void Emitter_ApplyDepthFade(E *, float, unsigned char *);
void EffectModel_SetVisible(void *, unsigned char);
int Particle_CheckVisibleModel(O *o, E *e, Mat4 *m)
{
    if ((e->flags & 0x40) || (e->flags & 0x80)) {
        D *d = ParticlePool_GetColor(o->f23E);
        Mat4 w, v;
        Vfpu_Mat4Mul(&w, EffectCamera_GetView(&v), m);
        Emitter_ApplyDepthFade(e, w.m[14], &d->c[3]);
        if (d->c[3] == 0) {
            if (o->spr) EffectModel_SetVisible(o->spr, 0);
            return 0;
        }
    }
    if (o->spr) EffectModel_SetVisible(o->spr, (unsigned int)(o->f23D & 8) >> 3);
    return 1;
}
