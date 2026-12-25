#include "game/effect_globals.h"
#include "game/effect_heap_funcs.h"
#include "game/effect_screen_funcs.h"
#include "game/frame_globals.h"
#include "game/gfx_vertex.h"
#include "game/psp_funcs.h"
#include "game/random_funcs.h"
#include "game/screen_break_globals.h"
#include "game/vec.h"
#include "game/vfpu_funcs.h"

extern "C" {
extern char *sceGeEdramGetAddr(void);
extern int D_08A2A400[4][256];
}

char *EffectScreen_GetDrawBuffer(void)
{
    char *p = sceGeEdramGetAddr();
    if (!(g_FrameIndex & 1))
        p += 0x44000;
    return p;
}

char *EffectScreen_GetShownBuffer(void)
{
    char *p = sceGeEdramGetAddr();
    if (g_FrameIndex & 1)
        p += 0x44000;
    return p;
}

typedef struct Vtx {
    int color;
    short x, y, z, w;
} Vtx;

void EffectScreen_DrawNoise(unsigned char alpha)
{
    int x = 0, y = 0;
    int i, j, k;
    for (x = 0, i = 0; i < 30; i++, x += 16) {
        for (y = 0, j = 0; j < 17; j++, y += 16) {
            int glyph = Random_Next() & 3;
            Vtx *v = (Vtx *)sceGuGetMemory(0xC0);
            int n = 0;
            for (k = 0; k < 256; k++) {
                int c = D_08A2A400[glyph][k];
                if (c) {
                    v[n].color = alpha << 24 | c;
                    v[n].x = x + k % 16;
                    v[n].y = y + k / 16;
                    v[n].z = 0;
                    n++;
                }
            }
            sceGuDrawArrayN(0, 0x80011C, 1, 0x10, 0, v);
        }
    }
}

int EffectScreen_Init(void)
{
    sceVfpuMemset((unsigned char *)(&g_EffectWorkBuffer), 0, 0x3A0);
    (*(int *)&g_ScreenBreak) = 0;
    int r1 = (int)EffectHeap_New(0xBE80);
    (*(int *)&g_ScreenBreak) = r1;
    return r1;
}

void EffectScreen_SetWorkBuffer(int x)
{
    (*(int *)g_EffectWorkBuffer) = x;
}

void EffectScreen_UseDrawBuffer(void)
{
    EffectScreen_SetDrawTexture(0x200, 0x200, 0x200);
}

void EffectScreen_SetDrawTexture(int p0, int p1, int p2)
{
    int r0 = (int)EffectScreen_GetDrawBuffer();
    sceGuTexFunc(0, 0);
    sceGuTexFilter(0x1, 0x1);
    sceGuTexMode(0x1, 0, 0, 0);
    sceGuTexImage(0, p0, p1, p2, (const void *)r0);
    sceGuScissor(0, 0, 0x1E0, 0x110);
}

void EffectScreen_UseShownBuffer(void)
{
    EffectScreen_SetShownTexture(0x200, 0x200, 0x200);
}

void EffectScreen_SetShownTexture(int p0, int p1, int p2)
{
    int r0 = (int)EffectScreen_GetShownBuffer();
    sceGuTexFunc(0, 0);
    sceGuTexFilter(0x1, 0x1);
    sceGuTexMode(0x1, 0, 0, 0);
    sceGuTexImage(0, p0, p1, p2, (const void *)r0);
    sceGuScissor(0, 0, 0x1E0, 0x110);
}

static inline void Set(Vec3WA *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
    v->w = 0;
}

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
    sceGuDrawArray(5, (void *)0x183, n, 0, v);
}

typedef struct DrawKind9Vtx {
    float u, v;
    int color;
    float x, y, z;
} DrawKind9Vtx;

typedef struct Arg {
    int r, g, b, a;
    Vec3 pos;
    float zoom;
    float amount;
} Arg;

#define COLOR(a) (((a) << 24 | b << 16) | (g << 8 | r))
#define DrawKind9VTX(q, a_, b_, c, d)                                                                                  \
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
    int st = (int)sceGuGetAllStatus();
    int n, ny, r, g, b, a;
    float w, h, sp, wx, zoom, wy, hx, hy, zx, zy, t, u, tv, x, y;
    DrawKind9Vtx *v, *q;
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
    v = (DrawKind9Vtx *)sceGuGetMemory((nx + ny * 2) * sizeof(DrawKind9Vtx));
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
        DrawKind9VTX(q, u, tv, (float)(int)t, (float)(int)h);
    }
    for (t = 0.0f; t < h; t += wy) {
        tv = 1.0f - t / h;
        u = 1.0f - ((Arg *)s)->amount * zoom * ((w - v->x) / hx);
        y = h - t;
        tv -= ((Arg *)s)->amount * zy * ((y - v->y) / hy);
        DrawKind9VTX(q, u, tv, (float)(int)w, (float)(int)y);
    }
    for (t = 0.0f; t < w; t += wx) {
        x = w - t;
        u = 1.0f - t / w - ((Arg *)s)->amount * zoom * ((x - v->x) / hx);
        tv = 0.0f;
        tv += ((Arg *)s)->amount * zy * v->y / hy;
        DrawKind9VTX(q, u, tv, (float)(int)x, 0.0f);
    }
    for (t = 0.0f; t < h; t += wy) {
        u = 0.0f;
        u += ((Arg *)s)->amount * zoom * pos.x / hx;
        tv = t / h - ((Arg *)s)->amount * zy * ((t - pos.y) / hy);
        DrawKind9VTX(q, u, tv, 0.0f, (float)(int)t);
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
    sceGuDrawArray(5, (void *)0x19F, n, 0, v);
    sceGuSetAllStatus((void *)st);
    sceGuTexScale(1.0f, 1.0f);
    sceGuTexFunc(0, 1);
    sceGuTexFilter(0, 0);
}

typedef struct CopyToWorkVtx {
    short u;
    short v;
    short x;
    short y;
    short z;
} CopyToWorkVtx;

void EffectScreen_CopyToWork(int a0)
{
    void *tex = EffectScreen_GetShownBuffer();
    int state = (int)sceGuGetAllStatus();
    void *fb = (*(void **)g_EffectWorkBuffer);
    if (fb) {
        CopyToWorkVtx *v;
        sceGuDrawBufferList((void *)1, (int *)fb, 0x100);
        sceGuDisable(5);
        sceGuTexFilter(1, 1);
        sceGuTexFunc(0, 0);
        sceGuScissor(0, 0, 0x100, 0x80);
        sceGuDisable(6);
        sceGuTexMode(1, 0, 0, 0);
        sceGuDisable(4);
        sceGuDisable(1);
        sceGuClear(1);
        sceGuSetStatus(0x15, 0);
        sceGuTexImage(0, 0x200, 0x200, 0x200, tex);
        v = (CopyToWorkVtx *)sceGuGetMemory(0xA0);
        v[0].u = 0;
        v[0].v = 0;
        v[0].x = 0;
        v[0].y = 0;
        v[0].z = 0;
        v[1].u = 0x3C;
        v[1].v = 0x110;
        v[1].x = 0x20;
        v[1].y = 0x80;
        v[1].z = 0;
        v[2].u = 0x3C;
        v[2].v = 0;
        v[2].x = 0x20;
        v[2].y = 0;
        v[2].z = 0;
        v[3].u = 0x78;
        v[3].v = 0x110;
        v[3].x = 0x40;
        v[3].y = 0x80;
        v[3].z = 0;
        v[4].u = 0x78;
        v[4].v = 0;
        v[4].x = 0x40;
        v[4].y = 0;
        v[4].z = 0;
        v[5].u = 0xB4;
        v[5].v = 0x110;
        v[5].x = 0x60;
        v[5].y = 0x80;
        v[5].z = 0;
        v[6].u = 0xB4;
        v[6].v = 0;
        v[6].x = 0x60;
        v[6].y = 0;
        v[6].z = 0;
        v[7].u = 0xF0;
        v[7].v = 0x110;
        v[7].x = 0x80;
        v[7].y = 0x80;
        v[7].z = 0;
        v[8].u = 0xF0;
        v[8].v = 0;
        v[8].x = 0x80;
        v[8].y = 0;
        v[8].z = 0;
        v[9].u = 0x12C;
        v[9].v = 0x110;
        v[9].x = 0xA0;
        v[9].y = 0x80;
        v[9].z = 0;
        v[10].u = 0x12C;
        v[10].v = 0;
        v[10].x = 0xA0;
        v[10].y = 0;
        v[10].z = 0;
        v[11].u = 0x168;
        v[11].v = 0x110;
        v[11].x = 0xC4;
        v[11].y = 0x80;
        v[11].z = 0;
        v[12].u = 0x168;
        v[12].v = 0;
        v[12].x = 0xC0;
        v[12].y = 0;
        v[12].z = 0;
        v[13].u = 0x1A4;
        v[13].v = 0x110;
        v[13].x = 0xE0;
        v[13].y = 0x80;
        v[13].z = 0;
        v[14].u = 0x1A4;
        v[14].v = 0;
        v[14].x = 0xE0;
        v[14].y = 0;
        v[14].z = 0;
        v[15].u = 0x1E0;
        v[15].v = 0x110;
        v[15].x = 0x100;
        v[15].y = 0x80;
        v[15].z = 0;
        sceGuEnable(9);
        sceGuColor(a0);
        sceGuDrawArray(6, (void *)0x800102, 0x10, 0, v);
    }
    sceGuSetAllStatus((void *)state);
    sceGuDrawBufferList((void *)1, (int *)((g_FrameIndex & 1) ? (void *)0x44000 : (void *)0), 0x200);
    sceGuScissor(0, 0, 0x1E0, 0x110);
}
