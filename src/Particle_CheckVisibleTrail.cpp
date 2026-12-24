#include "game/vec.h"
#include "game/particle.h"
#include "game/emitter.h"

extern "C" {
typedef struct D {
    unsigned char c[4];
} D;

typedef struct O {
    char p[0x30];
    Vec3 pos;
} O;

D *ParticlePool_GetColor(short);
Mat4 *EffectCamera_GetView(Mat4 *);
void Mat4_TransformPoint(Vec3 *, Vec3 *, Mat4 *);
void Emitter_ApplyDepthFade(Emitter *, float, unsigned char *);
Vec3 *Vfpu_Vec3Set(Vec3 *, float, float, float);

int Particle_CheckVisibleTrail(Particle *a, Emitter *e, O *o, float *out)
{
    Mat4 m;
    if ((e->flags & 0x40) || (e->flags & 0x80)) {
        D *d = ParticlePool_GetColor(a->node);
        Vec3 v;
        v.x = o->pos.x;
        v.y = o->pos.y;
        v.z = o->pos.z;
        Mat4_TransformPoint(&v, &v, EffectCamera_GetView(&m));
        Emitter_ApplyDepthFade(e, v.z, &d->c[3]);
        if (!d->c[3])
            return 0;
        if (out)
            *out = v.z;
    } else if (out) {
        Vec3 t;
        float x = o->pos.x, y = o->pos.y, z = o->pos.z;
        Vfpu_Vec3Set(&t, x, y, z);
        Mat4_TransformPoint(&t, &t, EffectCamera_GetView(&m));
        *out = t.z;
    }
    return 1;
}
}
