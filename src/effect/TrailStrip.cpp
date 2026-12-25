#include "game/trail_strip.h"
#include "game/camera_globals.h"
#include "game/game_camera.h"
#include "game/mem_funcs.h"
#include "game/psp_funcs.h"
#include "game/trail_strip_funcs.h"
#include "game/vec.h"
#include "game/vec_copy.h"
#include "game/vec_ops.h"
#include "game/vfpu_funcs.h"

using namespace vec_ops_plain;

inline void *operator new(unsigned int size)
{
    return Mem_New(size);
}

struct TrailStripView {
    Vec3WA points[32];
    int index, texture, color;
    float width;
    int count;

    TrailStripView() {}
};

extern TrailStripView *TrailStrip_Create(float a, TrailStripView *t, Vec3WA *src, int c, int d)
{
    int i;
    if (!t)
        t = new TrailStripView;
    for (i = 0; i < 32; i++)
        t->points[i] = *src;
    t->texture = c;
    t->color = d;
    t->width = a;
    t->index = 0;
    t->count = 0;
    TrailStrip_AddPoint((TrailStrip *)t, (const Vec3W *)src);
    return t;
}

void TrailStrip_AddPoint(TrailStrip *trailStrip, const Vec3W *v)
{
    trailStrip->points[trailStrip->index] = *v;
    trailStrip->index++;
    trailStrip->index &= 0x1F;
    trailStrip->count++;
    if (trailStrip->count > 32)
        trailStrip->count = 32;
}

void TrailStrip_Draw(TrailStrip *trailStrip)
{
    struct Mat4 m;
    sceGuSetStatus(1, 0);
    sceGuSetStatus(7, 0);
    sceGuSetStatus(9, 0);
    sceGuSetStatus(5, 0);
    sceGuDepthMask(0);
    sceGuBlendFunc(0, 2, 10, 0, -1);
    Vfpu_Mat4Identity(&m);
    sceGuSetMatrix(2, &m);
    TrailStrip_DrawQuads((const Vec3WA *)trailStrip, trailStrip->count, trailStrip->index, 0x20, trailStrip->texture,
        trailStrip->color, trailStrip->width);
    sceGuSetStatus(9, 1);
    sceGuSetStatus(5, 1);
    sceGuSetStatus(1, 1);
}

void TrailStrip_DrawNow(void *a)
{
    TrailStrip_Draw((TrailStrip *)a);
}

struct Vtx {
    float u, v;
    int col;
    Vec3 p;
};

void TrailStrip_DrawQuads(const Vec3WA *pts, int n, int idx, int mask, int c1, int c2, float w)
{
    if (n == 1)
        return;
    Vec3WA t, at, eye, dir, nn, cr, e, s, cr2, e2, s2;
    GameCamera *g = g_Camera;
    t.x = g->target.x;
    t.y = g->target.y;
    t.z = g->target.z;
    eye = t;
    t.x = g->eye.x;
    t.y = g->eye.y;
    t.z = g->eye.z;
    at = t;
    Sub(t, eye, at);
    dir = t;
    int i;
    int cnt = n * 2 - 2;
    float step = w / (float)(n - 1);
    float k = w;
    cnt += 2;
    int size = cnt * sizeof(Vtx);
    Vtx *vb = (Vtx *)sceGuGetMemory(size);
    Vtx *v = vb;
    for (int i = 0; i < n; i++) {
        const Vec3WA *a, *b;
        if (i == n - 1) {
            int ia = (idx - 1 - i) & (mask - 1), ib = (idx - i) & (mask - 1);
            const Vec3WA *z = &pts[ia];
            b = &pts[ib];
            a = z;
        } else {
            int ia = (idx - 1 - i) & (mask - 1), ib = (idx - 2 - i) & (mask - 1);
            a = (const Vec3WA *)((const char *)pts + ia * 16);
            b = (const Vec3WA *)((const char *)pts + ib * 16);
        }
        Sub(e, *a, *b);
        Vfpu_Vec3Cross(&cr, &e, &dir);
        nn = cr;
        Normalize(cr, nn);
        nn = cr;
        v->p = *(const Vec3 *)a;
        v->col = c1;
        Vtx *v2 = v + 1;
        Vec3 *q = &v2->p;
        float kk = k;
        Vec3WA *p2 = &s;
        Scale(s, nn, kk);
        Add(e, *a, s);
        *q = *(const Vec3 *)&e;
        v2->col = c2;
        v = v2;
        v++;
        k -= step;
    }
    int nv = cnt;
    int ty = 4;
    sceGuDrawArray(ty, (void *)0x19F, nv, 0, vb);
    vb = (Vtx *)sceGuGetMemory(cnt * sizeof(Vtx));
    v = vb;
    for (i = 0; i < n; i++) {
        const Vec3WA *a, *b;
        if (i == n - 1) {
            int ia = (idx - 1 - i) & (mask - 1), ib = (idx - i) & (mask - 1);
            a = &pts[ia];
            b = &pts[ib];
        } else {
            int ia = (idx - 1 - i) & (mask - 1), ib = (idx - 2 - i) & (mask - 1);
            a = (const Vec3WA *)((const char *)pts + (ia) * 16);
            b = (const Vec3WA *)((const char *)pts + (ib) * 16);
        }
        Sub(e2, *a, *b);
        Vfpu_Vec3Cross(&cr2, &e2, &dir);
        nn = cr2;
        Normalize(cr2, nn);
        nn = cr2;
        v->p = *(const Vec3 *)a;
        v->col = c1;
        Vtx *v2 = v + 1;
        Vec3 *q = &v2->p;
        Vec3WA *p2 = &s2;
        Scale(s2, nn, -w);
        Add(e2, *a, s2);
        *q = *(const Vec3 *)&e2;
        v2->col = c2;
        v = v2;
        v++;
        w -= step;
    }
    sceGuDrawArray(4, (void *)0x19F, cnt, 0, vb);
}
