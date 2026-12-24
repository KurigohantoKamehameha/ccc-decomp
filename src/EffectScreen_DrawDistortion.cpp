#include "game/gfx_vertex.h"
#include "game/vec.h"

extern "C" {
void Vfpu_Mat4Identity(Mat44A *);
void sceVfpuOrthoMatrix(Mat44A *, float, float, float, float, float, float);
void sceGuSetMatrix(int, Mat44A *);
void Vfpu_Mat4LookAt(Mat44A *, Vec3WA *, Vec3WA *, Vec3WA *);
void sceGuEnable(int);
void sceGuTexOffset(float, float);
void *sceGuGetMemory(int);
void sceGuDrawArray(int, int, int, const void *, const void *);
float Random_Float01(void);

static inline void Set(Vec3WA *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
    v->w = 0;
}

void sceGuTexWrap(int, int);
void sceGuColor(int);
#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define MIN(a, b) ((a) < (b) ? (a) : (b))

static inline int Ceil(float f)
{
    if (f - (float)(int)f != 0.0f)
        f += 1.0f;
    return (int)f;
}

static inline void Setup(void)
{
    Mat44A proj, view, world;
    Vec3WA at, eye, up;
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
}

#define VTX(q, a, b, c, d)                                                                                             \
    a = MIN(MAX(a, 0.0f), 1.0f);                                                                                       \
    b = MIN(MAX(b, 0.0f), 1.0f);                                                                                       \
    (q)->u = a;                                                                                                        \
    (q)->v = b;                                                                                                        \
    (q)->x = c;                                                                                                        \
    (q)->y = d;                                                                                                        \
    (q)->z = 0.0f;                                                                                                     \
    n++;                                                                                                               \
    q++

void EffectScreen_DrawDistortion(Vec3 pp, Vec3 ps, int col, int arg3)
{
    float px, py, wx, wy, w, h, cx, cy, xs, ys, t, r, u, tv, x, y;
    int ny, n;
    TexVertex *v, *q;
    Setup();
    sceGuTexOffset(0.0f, 0.0f);
    w = 512.0f;
    h = w;
    wx = ps.x;
    wy = ps.y;
    cx = w * 0.5f;
    t = h / wx;
    px = pp.x;
    cy = h * 0.5f;
    xs = h * wx / h;
    py = pp.y;
    ys = h * wy / h;
    n = Ceil(t) * 2 + 2;
    ny = Ceil(w / xs);
    v = (TexVertex *)sceGuGetMemory((n + ny * 2) * sizeof(TexVertex));
    v->u = px / w;
    v->v = py / w;
    v->x = px;
    v->y = py;
    v->z = 0.0f;
    n = 1;
    q = v + 1;
    for (t = 0.0f; t < w; t += wx) {
        r = Random_Float01();
        u = t / w - r * wy * ((t - v->x) / cx);
        tv = 1.0f - r * ys * ((w - v->y) / cy);
        VTX(q, u, tv, t, h);
    }
    for (t = 0.0f; t < h; t += xs) {
        r = Random_Float01();
        tv = 1.0f - t / h;
        u = 1.0f - r * wy * ((w - v->x) / cx);
        y = h - t;
        tv -= r * ys * ((y - v->y) / cy);
        VTX(q, u, tv, w, y);
    }
    for (t = 0.0f; t < w; t += wx) {
        r = Random_Float01();
        x = w - t;
        u = 1.0f - t / w - r * wy * ((x - v->x) / cx);
        tv = 0.0f;
        tv += r * ys * v->y / cy;
        VTX(q, u, tv, x, 0.0f);
    }
    for (t = 0.0f; t < h; t += xs) {
        r = Random_Float01();
        u = 0.0f;
        u += r * wy * px / cx;
        tv = t / w - r * ys * ((t - py) / cy);
        VTX(q, u, tv, 0.0f, t);
    }
    q->u = v[1].u;
    q->v = v[1].v;
    q->x = v[1].x;
    q->y = v[1].y;
    q->z = v[1].z;
    n++;
    sceGuTexWrap(1, 1);
    sceGuEnable(4);
    sceGuEnable(9);
    sceGuColor(col);
    sceGuDrawArray(5, 0x183, n, 0, v);
}
}
