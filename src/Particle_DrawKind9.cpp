#include "game/vec.h"
#include "game/particle.h"
struct Emitter;
#ifdef __cplusplus
extern "C" {
#endif
typedef struct __attribute__((aligned(16))) Mat {
    float m[12];
    float x, y, z, w;
} Mat;

typedef struct Spr {
    int r, g, b, a;
    float x, y, z, u, v;
} Spr;

typedef struct Node {
    char pad0[0x30];
    float x, y, z;
    char pad3C[0x98];
    signed char flags;
} Node;

Node *ParticlePool_GetMatrix(int);
void Vfpu_Mat4Identity(Mat *);
Mat *EffectCamera_GetView(Mat *);
void Vfpu_Mat4Mul(Mat *, Mat *, Mat *);
Mat *EffectCamera_GetProjection(Mat *);
void Mat4_TransformPoint(Vec3 *, Vec3 *, Mat *);
void Vfpu_Vec3Scale(Vec3 *, Vec3 *, float);
void EffectScreen_DrawKind9(Spr *);

void Particle_DrawKind9(Particle *o, Emitter *emitter, int arg2)
{
    Spr d;
    float x = 0.0f, y = x, z = y;
    if (o && (Node *)emitter) {
        Node *p = ParticlePool_GetMatrix(o->node);
        if (!(((Node *)emitter)->flags & 0x10)) {
            Mat a, m, b;
            Vec3 v;
            float s;
            Vfpu_Mat4Identity(&m);
            m.x = p->x;
            m.y = p->y;
            m.z = p->z;
            Vfpu_Mat4Mul(&m, EffectCamera_GetView(&b), &m);
            v.x = m.x;
            v.y = m.y;
            v.z = m.z;
            if (!(v.z < 0.0f))
                return;
            s = 1.0f / -v.z;
            Mat4_TransformPoint(&v, &v, EffectCamera_GetProjection(&a));
            Vfpu_Vec3Scale(&v, &v, s);
            x = (v.x * 0.5f + 0.5f) * 480.0f;
            y = (v.y * -0.5f + 0.5f) * 272.0f;
            z = (v.z + 1.0f) * 16777215.0f;
        } else {
            x = p->x;
            y = p->y;
            z = p->z;
        }
    }
    {
        {
            int r = o->red, g = o->green, b = o->blue, a = o->alpha;
            float v = o->scale.x, u = o->scale.y;
            d.r = r;
            d.g = g;
            d.b = b;
            d.a = a;
            d.x = x;
            d.y = y;
            d.z = z;
            d.v = v;
            d.u = u;
        }
        EffectScreen_DrawKind9(&d);
    }
}
#ifdef __cplusplus
}
#endif
