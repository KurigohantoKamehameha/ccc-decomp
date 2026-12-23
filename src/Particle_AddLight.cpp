#include "game/vec.h"

#ifdef __cplusplus
extern "C" {
#endif
typedef struct Obj { char p0[0x100]; float f100; char p104[0x4C]; float r, g, b, f15C; unsigned char cr, cg, cb; } Obj;
void Particle_GetWorldPos(Obj *, Vec3 *);
void *EffectContext_GetEffect(void);
void Effect_AddLight(void *, Vec3 *, Vec3 *, float);
#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define MIN(a, b) ((a) < (b) ? (a) : (b))
void Particle_AddLight(Obj *o) {
    Vec3 v, c;
    float s = o->f100;
    if (o->f100 != 0.0f) {
        int r = o->cr * o->r;
        int g = o->cg * o->g;
        int b = o->cb * o->b;
        { int r1 = MIN(MAX(r, 0), 255); int g1 = MIN(MAX(g, 0), 255); int b1 = MIN(MAX(b, 0), 255);
        c.x = r1 * (1.0f / 255.0f); c.y = g1 * (1.0f / 255.0f); c.z = b1 * (1.0f / 255.0f); }
        { float q = o->f100 * o->f100; Particle_GetWorldPos(o, &v); Effect_AddLight(EffectContext_GetEffect(), &v, &c, q); }
    }
}
#ifdef __cplusplus
}
#endif
