#include "game/vec.h"

extern "C" {
typedef struct Vtx {
    float u, v;
    int color;
    float x, y, z;
} Vtx;

typedef struct Arg {
    int r, g, b, a;
    Vec3 pos;
    float zoom;
    float amount;
} Arg;

void Vfpu_Mat4Identity(Mat44A *);
void sceVfpuOrthoMatrix(Mat44A *, float, float, float, float, float, float);
void sceGuSetMatrix(int, Mat44A *);
void Vfpu_Mat4LookAt(Mat44A *, Vec3WA *, Vec3WA *, Vec3WA *);
void sceGuEnable(int);
void sceGuTexOffset(float, float);
void *sceGuGetMemory(int);
void sceGuDrawArray(int, int, int, const void *, const void *);
int sceGuGetAllStatus(void);
void sceGuDisable(int);
void sceGuTexFunc(int, int);
void sceGuTexFilter(int, int);
void sceGuTexMode(int, int, int, int);
void sceGuScissor(int, int, int, int);
void sceGuDepthMask(int);
int EffectScreen_UseShownBuffer(void);
void sceGuSetAllStatus(int);
void sceGuTexScale(float, float);

static inline void Set(Vec3WA *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
    v->w = 0;
}

void sceGuTexWrap(int, int);
#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define MIN(a, b) ((a) < (b) ? (a) : (b))

static inline int Ceil(float f)
{
    if (f - (float)(int)f != 0.0f)
        f += 1.0f;
    return (int)f;
}

#define COLOR(a) (((a) << 24 | b << 16) | (g << 8 | r))
#define VTX(q, a_, b_, c, d)                                                                                           \
    a_ = MIN(MAX(a_, 0.0f), 1.0f);                                                                                     \
    b_ = MIN(MAX(b_, 0.0f), 1.0f);                                                                                     \
    (q)->u = a_;                                                                                                       \
    (q)->v = b_;                                                                                                       \
    (q)->x = c;                                                                                                        \
    (q)->y = d;                                                                                                        \
    (q)->z = 0.0f;                                                                                                     \
    (q)->color = COLOR(a);                                                                                             \
    n++;                                                                                                               \
    q++

void EffectScreen_DrawKind9(void *s)
{
    Mat44A proj, view, world;
    Vec3WA at, eye, up;
    int st = sceGuGetAllStatus();
    int n, ny, r, g, b, a;
    float w, h, sp, wx, zoom, wy, hx, hy, zx, zy, t, u, tv, x, y;
    Vtx *v, *q;
    Set(&at, 0.0f, 0.0f, 0.0f);
    Set(&eye, 0.0f, 0.0f, 1.0f);
    Set(&up, 0.0f, 1.0f, 0.0f);
    Vfpu_Mat4Identity(&proj);
    sceVfpuOrthoMatrix(&proj, 0.0f, 480.0f, 272.0f, 0.0f, 0.01f, 3000.0f);
    sceGuSetMatrix(0, &proj);
    Vfpu_Mat4Identity(&view);
    Vfpu_Mat4LookAt(&view, &eye, &at, &up);
    sceGuSetMatrix(1, &view);
    Vfpu_Mat4Identity(&world);
    sceGuSetMatrix(2, &world);
    sceGuEnable(4);
    sceGuDisable(1);
    sceGuTexOffset(0.0f, 0.0f);
    sceGuTexFunc(0, 0);
    sceGuTexFilter(1, 1);
    sceGuTexMode(1, 0, 0, 0);
    sceGuScissor(0, 0, 480, 272);
    sceGuEnable(9);
    sceGuDepthMask(1);
    EffectScreen_UseShownBuffer();
    w = 512.0f;
    h = w;
    wx = 3.0f;
    zoom = ((Arg *)s)->zoom;
    Vec3 pos;
    pos.x = ((Arg *)s)->pos.x;
    pos.y = ((Arg *)s)->pos.y;
    pos.z = ((Arg *)s)->pos.z;
    r = ((Arg *)s)->r;
    g = ((Arg *)s)->g;
    b = ((Arg *)s)->b;
    hx = w * 0.5f;
    hy = h * 0.5f;
    wy = h * wx / w;
    a = ((Arg *)s)->a;
    t = w / wx;
    zy = w * zoom / h;
    int nx = Ceil(t) * 2 + 2;
    ny = Ceil(h / wy);
    v = (Vtx *)sceGuGetMemory((nx + ny * 2) * sizeof(Vtx));
    v->u = pos.x / w;
    v->v = pos.y / h;
    v->x = pos.x;
    v->y = pos.y;
    v->z = 0.0f;
    v->color = b << 16 | g << 8 | r;
    n = 1;
    q = v + 1;
    for (t = 0.0f; t < w; t += wx) {
        u = t / w - ((Arg *)s)->amount * zoom * ((t - v->x) / hx);
        tv = 1.0f - ((Arg *)s)->amount * zy * ((h - v->y) / hy);
        VTX(q, u, tv, (float)(int)t, (float)(int)h);
    }
    for (t = 0.0f; t < h; t += wy) {
        tv = 1.0f - t / h;
        u = 1.0f - ((Arg *)s)->amount * zoom * ((w - v->x) / hx);
        y = h - t;
        tv -= ((Arg *)s)->amount * zy * ((y - v->y) / hy);
        VTX(q, u, tv, (float)(int)w, (float)(int)y);
    }
    for (t = 0.0f; t < w; t += wx) {
        x = w - t;
        u = 1.0f - t / w - ((Arg *)s)->amount * zoom * ((x - v->x) / hx);
        tv = 0.0f;
        tv += ((Arg *)s)->amount * zy * v->y / hy;
        VTX(q, u, tv, (float)(int)x, 0.0f);
    }
    for (t = 0.0f; t < h; t += wy) {
        u = 0.0f;
        u += ((Arg *)s)->amount * zoom * pos.x / hx;
        tv = t / h - ((Arg *)s)->amount * zy * ((t - pos.y) / hy);
        VTX(q, u, tv, 0.0f, (float)(int)t);
    }
    q->u = v[1].u;
    q->v = v[1].v;
    q->x = v[1].x;
    q->y = v[1].y;
    q->z = v[1].z;
    q->color = v[1].color;
    n++;
    sceGuTexWrap(1, 1);
    sceGuEnable(4);
    sceGuEnable(9);
    sceGuDrawArray(5, 0x19F, n, 0, v);
    sceGuSetAllStatus(st);
    sceGuTexScale(1.0f, 1.0f);
    sceGuTexFunc(0, 1);
    sceGuTexFilter(0, 0);
}
}
