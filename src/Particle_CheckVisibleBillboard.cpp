#include "game/vec.h"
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

void Emitter_ApplyDepthFade(struct Emitter *, unsigned char *, float);

int Particle_CheckVisibleBillboard(Particle *a0, Emitter *a1, ParticleMtx4 *a2, float *a3)
{
    struct Ctx *ctx = (Ctx *)ParticlePool_GetMatrix(a0->node);
    struct ParticleMtx4 tmp;
    struct ParticleMtx4 m;

    struct Vec3 p;
    {
        float x = a2->t[0];
        float y = a2->t[1];
        float z = a2->t[2];
        Vfpu_Vec3Set(&p, x, y, z);
    }

    Vfpu_Mat4Identity(&m);
    m.t[0] = a2->t[0];
    m.t[1] = a2->t[1];
    m.t[2] = a2->t[2];
    Vfpu_Mat4Mul(&m, EffectCamera_GetView(&tmp), &m);
    if ((a1->flags & 0x40) || (a1->flags & 0x80)) {
        Emitter_ApplyDepthFade(a1, &ctx->alpha, a2->t[2]);
        if (ctx->alpha == 0) {
            return 0;
        }
    }
    if (EffectContext_IsOutsideView(m.t[0], m.t[1], m.t[2], ctx->radius)) {
        return 0;
    }
    if (a1->flags2 & 1) {
        float x = p.x;
        float y = p.y;
        float z = p.z;
        Particle_CheckVisibleStub(a0, ctx->col, x, y, z);
    }
    if (a3) {
        *a3 = a2->t[2];
    }
    return 1;
}
}
