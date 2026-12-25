#include "game/vec.h"
#include "game/particle.h"
#include "game/emitter.h"
#include "game/effect_camera_funcs.h"
#include "game/emitter_funcs.h"
#include "game/mat4_funcs.h"
#include "game/particle_pool_funcs.h"
#include "game/vfpu_funcs.h"

extern "C" {
int Particle_CheckVisibleTrail(Particle *particle, Emitter *emitter, ParticleNode *matrix, float *outDepth)
{
    Mat4 viewMatrix;
    if ((emitter->flags & 0x40) || (emitter->flags & 0x80)) {
        unsigned char *color = (unsigned char *)ParticlePool_GetColor(particle->node);
        Vec3 viewPos;
        viewPos.x = matrix->matrix.m[12];
        viewPos.y = matrix->matrix.m[13];
        viewPos.z = matrix->matrix.m[14];
        Mat4_TransformPoint(
            (float *)&viewPos, (const float *)&viewPos, (const float *)EffectCamera_GetView(&viewMatrix));
        Emitter_ApplyDepthFade(emitter, viewPos.z, &color[3]);
        if (!color[3])
            return 0;
        if (outDepth)
            *outDepth = viewPos.z;
    } else if (outDepth) {
        Vec3 viewPos;
        float x = matrix->matrix.m[12], y = matrix->matrix.m[13], z = matrix->matrix.m[14];
        Vfpu_Vec3Set(&viewPos, x, y, z);
        Mat4_TransformPoint(
            (float *)&viewPos, (const float *)&viewPos, (const float *)EffectCamera_GetView(&viewMatrix));
        *outDepth = viewPos.z;
    }
    return 1;
}
}
