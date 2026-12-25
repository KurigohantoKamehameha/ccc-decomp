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

int Particle_CheckVisibleTrail(Particle *particle, Emitter *emitter, ParticleView *matrix, float *outDepth)
{
    Mat4 viewMatrix;
    if ((emitter->flags & 0x40) || (emitter->flags & 0x80)) {
        D *color = (D *)ParticlePool_GetColor(particle->node);
        Vec3 viewPos;
        viewPos.x = matrix->pos.x;
        viewPos.y = matrix->pos.y;
        viewPos.z = matrix->pos.z;
        Mat4_TransformPoint(
            (float *)&viewPos, (const float *)&viewPos, (const float *)EffectCamera_GetView(&viewMatrix));
        Emitter_ApplyDepthFade(emitter, viewPos.z, &color->c[3]);
        if (!color->c[3])
            return 0;
        if (outDepth)
            *outDepth = viewPos.z;
    } else if (outDepth) {
        Vec3 t;
        float x = matrix->pos.x, y = matrix->pos.y, z = matrix->pos.z;
        Vfpu_Vec3Set(&t, x, y, z);
        Mat4_TransformPoint((float *)&t, (const float *)&t, (const float *)EffectCamera_GetView(&viewMatrix));
        *outDepth = t.z;
    }
    return 1;
}
}
