#include "game/vec.h"

struct Mtx4 {
    float m[3][4];
    float t[4];
} __attribute__((aligned(16)));
struct Sub {
    char pad00[0xD4];
    signed char fD4;
    signed char fD5;
};
struct Ctx {
    char pad00[0x40];
    unsigned char col[3];
    unsigned char f43;
    float f44;
};
struct Obj {
    char pad00[0x23E];
    short f23E;
};
struct Ctx *ParticlePool_GetMatrix(short);
void func_08998788(struct Vec3 *, float, float, float);
void Vfpu_Mat4Identity(struct Mtx4 *);
struct Mtx4 *EffectCamera_GetView(struct Mtx4 *);
void Vfpu_Mat4Mul(struct Mtx4 *, struct Mtx4 *, struct Mtx4 *);
void Emitter_ApplyDepthFade(struct Sub *, unsigned char *, float);
int EffectContext_IsOutsideView(float, float, float, float);
void func_0894893C(struct Obj *, unsigned char *, float, float, float);
int Particle_CheckVisibleBillboard(struct Obj *a0, struct Sub *a1, struct Mtx4 *a2, float *a3) {
    struct Ctx *ctx = ParticlePool_GetMatrix(a0->f23E);
    struct Mtx4 tmp;
    struct Mtx4 m;
    struct Vec3 p;
    { float x = a2->t[0]; float y = a2->t[1]; float z = a2->t[2]; func_08998788(&p, x, y, z); }
    Vfpu_Mat4Identity(&m);
    m.t[0] = a2->t[0];
    m.t[1] = a2->t[1];
    m.t[2] = a2->t[2];
    Vfpu_Mat4Mul(&m, EffectCamera_GetView(&tmp), &m);
    if ((a1->fD4 & 0x40) || (a1->fD4 & 0x80)) {
        Emitter_ApplyDepthFade(a1, &ctx->f43, a2->t[2]);
        if (ctx->f43 == 0) {
            return 0;
        }
    }
    if (EffectContext_IsOutsideView(m.t[0], m.t[1], m.t[2], ctx->f44)) {
        return 0;
    }
    if (a1->fD5 & 1) { float x = p.x; float y = p.y; float z = p.z; func_0894893C(a0, ctx->col, x, y, z); }
    if (a3) {
        *a3 = a2->t[2];
    }
    return 1;
}
