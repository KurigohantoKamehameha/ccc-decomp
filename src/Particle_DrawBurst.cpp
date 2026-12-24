#include "game/gfx_vertex.h"
#include "game/vec.h"
#include "game/particle.h"
#include "game/emitter.h"
#ifdef __cplusplus
extern "C" {
#endif
typedef struct Node {
    float m[4][4];
    unsigned char c[4];
} Node;

void Vfpu_Mat4Identity(Mat44A *);
void Vfpu_Mat4Mul(Mat44A *, Mat44A *, Mat44A *);
void Vfpu_Vec3Scale(Vec3 *, Vec3 *, float);
Mat44A *EffectCamera_GetView(Mat44A *);
Mat44A *EffectCamera_GetProjection(Mat44A *);
void Mat4_TransformPoint(Vec3 *, Vec3 *, Mat44A *);
Node *ParticlePool_GetMatrix(short);
float Math_DegToRad(float);
float Vfpu_Sinf(float);
float Vfpu_Cosf(float);
int ColorKeys_GetBlend(int);
void sceVfpuOrthoMatrix(Mat44A *, float, float, float, float, float, float);
void sceGuSetMatrix(int, Mat44A *);
void Vfpu_Mat4LookAt(Mat44A *, Vec3WA *, Vec3WA *, Vec3WA *);
void sceGuEnable(int);
void sceGuTexOffset(float, float);
void sceGuTexWrap(int, int);
void sceGuBlendFunc(int, int, int, int, int);
void *sceGuGetMemory(int);
void sceGuDrawArray(int, int, int, const void *, const void *);

static inline void Set(Vec3WA *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
    v->w = 0;
}

static inline void Pos(TexColorVertex *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

void Particle_DrawBurst(Particle *e, Emitter *o, int arg2)
{
    Mat44A m0, m1, m2, world;
    Vec3 size, pos, scr, half;
    Vec3WA at, eye, up;
    Node *n;
    TexColorVertex *v, *q;
    unsigned char *c;
    float lim, rx, ry, a, b, d, ang;
    int i, iw, ih, blend;
    Mat44A *view = &m2, *look = &m1;
    int one = 1, two = 2;
    float scale = 1.0f;
    int cnt = 10;
    unsigned int cc;
    float P134, P138, P13C;
    size = e->scale;
    lim = size.z;
    a = e->textureTime;
    b = e->distortU;
    d = e->distortV;
    P134 = e->rotation.x;
    P138 = e->rotation.y;
    P13C = e->rotation.z;
    if (P134 > 0.0f)
        a = P134 * 57.29578f;
    if (P138 > 0.0f)
        b = P138 * 57.29578f;
    if (P13C > 0.0f)
        d = P13C * 57.29578f;
    n = ParticlePool_GetMatrix(e->node);
    c = n->c;
    if (!(o->flags & 0x10)) {
        Vfpu_Mat4Identity(&m2);
        Vfpu_Mat4Identity(&m1);
        Vfpu_Mat4Identity(&m0);
        m2.m[3][0] = n->m[3][0];
        m2.m[3][1] = n->m[3][1];
        m2.m[3][2] = n->m[3][2];
        Vfpu_Mat4Mul(&m2, EffectCamera_GetView(&m1), &m2);
        pos.x = m2.m[3][0];
        pos.y = m2.m[3][1];
        pos.z = m2.m[3][2];
        if (pos.z < 0.0f)
            scale = 1.0f / -pos.z;
        half.x = size.x * 0.5f;
        half.y = size.y * 0.5f;
        half.z = 0.0f;
        Mat4_TransformPoint(&pos, &pos, EffectCamera_GetProjection(&m0));
        Vfpu_Vec3Scale(&pos, &pos, scale);
        scr.x = (pos.x * 0.5f + 0.5f) * 480.0f;
        scr.y = (pos.y * -0.5f + 0.5f) * 272.0f;
        scr.z = (pos.z + 1.0f) * 16777215.0f;
        Mat4_TransformPoint(&size, &half, EffectCamera_GetProjection(&m0));
        Vfpu_Vec3Scale(&size, &size, scale);
        half.x = size.x * 480.0f;
        half.y = size.y * 272.0f;
    } else {
        scr.x = n->m[3][0];
        scr.y = n->m[3][1];
        scr.z = n->m[3][2];
        half.x = size.x;
        half.y = size.y;
        half.z = 0.0f;
        size.x = size.x / 480.0f;
        size.y = size.y / 272.0f;
    }
    iw = (int)(half.x * 0.5f);
    ih = (int)(half.y * 0.5f);
    rx = size.x * lim;
    ry = size.y * lim;
    float iu = 1.0f / 480.0f, iv = 1.0f / 272.0f;
    if (rx > lim)
        rx = lim;
    if (ry > lim)
        ry = lim;
    ang = 0.0f;
    v = (TexColorVertex *)sceGuGetMemory(0xF0);
    i = 0;
    q = v;
    for (i = 0, q = v; i < cnt; i++, q++) {
        if (i == 0) {
            q->x = scr.x;
            q->y = scr.y;
            q->z = 0.0f;
            q->u = q->x * iu;
            q->v = q->y * iv;
            q->u += Vfpu_Sinf(Math_DegToRad(a)) * rx * b;
            q->v += Vfpu_Cosf(Math_DegToRad(a)) * ry * d;
            cc = c[1] << 8 | c[0];
            cc |= c[3] << 24;
            cc |= c[2] << 16;
            q->color = cc;
            q->u *= 0.9375f;
            q->v *= 0.53125f;
        } else if (i == cnt - 1) {
            q->x = v[1].x;
            q->y = v[1].y;
            q->z = 0.0f;
            q->u = v[1].u;
            q->v = v[1].v;
            q->color = v[1].color;
        } else {
            float s, k;
            s = Vfpu_Sinf(Math_DegToRad(ang));
            k = Vfpu_Cosf(Math_DegToRad(ang));
            ang += 45.0f;
            Pos(q, scr.x + s * iw, scr.y + k * ih, 0.0f);
            q->u = q->x * iu;
            q->v = q->y * iv;
            q->color = c[2] << 16 | c[1] << 8 | c[0];
            q->u *= 0.9375f;
            q->v *= 0.53125f;
        }
    }
    Set(&at, 0.0f, 0.0f, 0.0f);
    Set(&eye, 0.0f, 0.0f, 1.0f);
    Set(&up, 0.0f, 1.0f, 0.0f);
    Vfpu_Mat4Identity(&m2);
    sceVfpuOrthoMatrix(&m2, 0.0f, 480.0f, 272.0f, 0.0f, 0.01f, 3000.0f);
    sceGuSetMatrix(0, &m2);
    Vfpu_Mat4Identity(&m1);
    Vfpu_Mat4LookAt(&m1, &eye, &at, &up);
    sceGuSetMatrix(1, &m1);
    Vfpu_Mat4Identity(&world);
    sceGuSetMatrix(2, &world);
    blend = ColorKeys_GetBlend(((int)o->colorKeys));
    if (blend == 0)
        sceGuBlendFunc(0, 2, 3, 0, 0);
    else if (blend == one)
        sceGuBlendFunc(0, 2, 10, 0, -1);
    else if (blend == two)
        sceGuBlendFunc(2, 2, 10, 0, -1);
    else if (blend == 3)
        sceGuBlendFunc(0, 2, 1, 0, 0);
    sceGuEnable(4);
    sceGuTexOffset(0.0f, 0.0f);
    sceGuTexWrap(0, 0);
    sceGuEnable(9);
    sceGuDrawArray(5, 0x19F, cnt, 0, v);
}
#ifdef __cplusplus
}
#endif
