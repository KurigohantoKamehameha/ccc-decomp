#include "game/vec.h"
#include "game/emitter_funcs.h"
#include "game/particle.h"
#include "game/emitter.h"
#include "game/vfpu_funcs.h"
#include "game/effect_camera_funcs.h"
#include "game/particle_funcs.h"
#include "game/particle_pool_funcs.h"
#include "game/effect_context_funcs.h"

extern "C" {
struct ParticleMtx4 {
    float m[3][4];
    float t[4];
} __attribute__((aligned(16)));

struct Ctx {
    char pad00[0x40];
    unsigned char col[3];
    unsigned char alpha;
    float radius;
};

int Particle_CheckVisibleBillboard(Particle *particle, Emitter *emitter, ParticleMtx4 *matrix, float *outDepth)
{
    struct Ctx *ctx = (Ctx *)ParticlePool_GetMatrix(particle->node);
    struct ParticleMtx4 tmp;
    struct ParticleMtx4 viewMatrix;

    struct Vec3 pos;
    {
        float x = matrix->t[0];
        float y = matrix->t[1];
        float z = matrix->t[2];
        Vfpu_Vec3Set(&pos, x, y, z);
    }

    Vfpu_Mat4Identity(&viewMatrix);
    viewMatrix.t[0] = matrix->t[0];
    viewMatrix.t[1] = matrix->t[1];
    viewMatrix.t[2] = matrix->t[2];
    Vfpu_Mat4Mul(&viewMatrix, EffectCamera_GetView(&tmp), &viewMatrix);
    if ((emitter->flags & 0x40) || (emitter->flags & 0x80)) {
        Emitter_ApplyDepthFade(emitter, matrix->t[2], &ctx->alpha);
        if (ctx->alpha == 0) {
            return 0;
        }
    }
    if (EffectContext_IsOutsideView(viewMatrix.t[0], viewMatrix.t[1], viewMatrix.t[2], ctx->radius)) {
        return 0;
    }
    if (emitter->flags2 & 1) {
        float x = pos.x;
        float y = pos.y;
        float z = pos.z;
        Particle_CheckVisibleStub(particle, ctx->col, x, y, z);
    }
    if (outDepth) {
        *outDepth = matrix->t[2];
    }
    return 1;
}
}
