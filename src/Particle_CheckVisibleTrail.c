#include "game/vec.h"

typedef struct E { char p[0xD4]; signed char flags; } E;
typedef struct D { unsigned char c[4]; } D;
typedef struct O { char p[0x30]; Vec3 pos; } O;
typedef struct A { char p[0x23E]; short id; } A;
D *ParticlePool_GetColor(short);
Mat4 *EffectCamera_GetView(Mat4 *);
void Mat4_TransformPoint(Vec3 *, Vec3 *, Mat4 *);
void Emitter_ApplyDepthFade(E *, float, unsigned char *);
Vec3 *func_08998788(Vec3 *, float, float, float);
int Particle_CheckVisibleTrail(A *a, E *e, O *o, float *out)
{
    Mat4 m;
    if ((e->flags & 0x40) || (e->flags & 0x80)) {
        D *d = ParticlePool_GetColor(a->id);
        Vec3 v;
        v.x = o->pos.x;
        v.y = o->pos.y;
        v.z = o->pos.z;
        Mat4_TransformPoint(&v, &v, EffectCamera_GetView(&m));
        Emitter_ApplyDepthFade(e, v.z, &d->c[3]);
        if (!d->c[3]) return 0;
        if (out) *out = v.z;
    } else if (out) {
        Vec3 t;
        float x = o->pos.x, y = o->pos.y, z = o->pos.z;
        func_08998788(&t, x, y, z);
        Mat4_TransformPoint(&t, &t, EffectCamera_GetView(&m));
        *out = t.z;
    }
    return 1;
}
