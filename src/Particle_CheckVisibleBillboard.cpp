#include "game/vec.h"
#include "game/particle.h"
#include "game/emitter.h"

extern "C" {
struct Mtx4 {
    float m[3][4];
    float t[4];
} __attribute__((aligned(16)));

struct Ctx {
    char pad00[0x40];
    unsigned char col[3];
    unsigned char alpha;
    float radius;
};

struct Ctx *ParticlePool_GetMatrix(short);
void Vfpu_Vec3Set(struct Vec3 *, float, float, float);
void Vfpu_Mat4Identity(struct Mtx4 *);
struct Mtx4 *EffectCamera_GetView(struct Mtx4 *);
void Vfpu_Mat4Mul(struct Mtx4 *, struct Mtx4 *, struct Mtx4 *);
void Emitter_ApplyDepthFade(struct Emitter *, unsigned char *, float);
int EffectContext_IsOutsideView(float, float, float, float);
void Particle_CheckVisibleStub(struct Particle *, unsigned char *, float, float, float);

int Particle_CheckVisibleBillboard(struct Particle *a0, struct Emitter *a1, struct Mtx4 *a2, float *a3)
{
    struct Ctx *ctx = ParticlePool_GetMatrix(a0->node);
    struct Mtx4 tmp;
    struct Mtx4 m;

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
