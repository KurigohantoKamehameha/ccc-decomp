#include "game/vec.h"
#include "game/particle.h"
#include "game/emitter.h"
#include "game/effect_camera_funcs.h"
#include "game/emitter_funcs.h"
#include "game/mat4_funcs.h"
#include "game/particle_pool_funcs.h"
#include "game/vfpu_funcs.h"

extern "C" {
typedef struct D {
    unsigned char c[4];
} D;

typedef struct ParticleView {
    char p[0x30];
    Vec3 pos;
} ParticleView;

int Particle_CheckVisibleTrail(Particle *particle, Emitter *emitter, ParticleView *o, float *out)
{
    Mat4 m;
    if ((emitter->flags & 0x40) || (emitter->flags & 0x80)) {
        D *d = (D *)ParticlePool_GetColor(particle->node);
        Vec3 v;
        v.x = o->pos.x;
        v.y = o->pos.y;
        v.z = o->pos.z;
        Mat4_TransformPoint((float *)&v, (const float *)&v, (const float *)EffectCamera_GetView(&m));
        Emitter_ApplyDepthFade(emitter, v.z, &d->c[3]);
        if (!d->c[3])
            return 0;
        if (out)
            *out = v.z;
    } else if (out) {
        Vec3 t;
        float x = o->pos.x, y = o->pos.y, z = o->pos.z;
        Vfpu_Vec3Set(&t, x, y, z);
        Mat4_TransformPoint((float *)&t, (const float *)&t, (const float *)EffectCamera_GetView(&m));
        *out = t.z;
    }
    return 1;
}
}
