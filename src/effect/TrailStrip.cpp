#include "game/new_size.h"
#include "game/trail_strip.h"
#include "game/camera_globals.h"
#include "game/game_camera.h"
#include "game/gfx_vertex.h"
#include "game/mem_funcs.h"
#include "game/psp_funcs.h"
#include "game/trail_strip_funcs.h"
#include "game/vec.h"
#include "game/vec_copy.h"
#include "game/vec_ops.h"
#include "game/vfpu_funcs.h"
#include "game/gu.h"

using namespace vec_ops_plain;

GLOBAL_INLINE void *operator new(NewSize size)
{
    return Mem_New(size);
}

struct TrailStripView {
    Vec3WA points[32];
    int index, color, edgeColor;
    float width;
    int count;

    TrailStripView() {}
};

TrailStripView *TrailStrip_Create(float width, TrailStripView *trailStrip, Vec3WA *point, int color, int edgeColor)
{
    int i;
    if (!trailStrip)
        trailStrip = new TrailStripView;
    for (i = 0; i < 32; i++)
        trailStrip->points[i] = *point;
    trailStrip->color = color;
    trailStrip->edgeColor = edgeColor;
    trailStrip->width = width;
    trailStrip->index = 0;
    trailStrip->count = 0;
    TrailStrip_AddPoint((TrailStrip *)trailStrip, (const Vec3W *)point);
    return trailStrip;
}

void TrailStrip_AddPoint(TrailStrip *trailStrip, const Vec3W *point)
{
    trailStrip->points[trailStrip->index] = *point;
    trailStrip->index++;
    trailStrip->index &= 0x1F;
    trailStrip->count++;
    if (trailStrip->count > 32)
        trailStrip->count = 32;
}

void TrailStrip_Draw(TrailStrip *trailStrip)
{
    struct Mat4 identity;
    sceGuSetStatus(GU_DEPTH_TEST, 0);
    sceGuSetStatus(GU_FOG, 0);
    sceGuSetStatus(GU_TEXTURE, 0);
    sceGuSetStatus(GU_CULL_FACE, 0);
    sceGuDepthMask(0);
    sceGuBlendFunc(GU_ADD, GU_SRC_ALPHA, GU_FIXED, 0, -1);
    Vfpu_Mat4Identity(&identity);
    sceGuSetMatrix(GU_MATRIX_WORLD, &identity);
    TrailStrip_DrawQuads((const Vec3WA *)trailStrip, trailStrip->count, trailStrip->index, 0x20, trailStrip->color,
        trailStrip->edgeColor, trailStrip->width);
    sceGuSetStatus(GU_TEXTURE, 1);
    sceGuSetStatus(GU_CULL_FACE, 1);
    sceGuSetStatus(GU_DEPTH_TEST, 1);
}

void TrailStrip_DrawNow(void *trailStrip)
{
    TrailStrip_Draw((TrailStrip *)trailStrip);
}

void TrailStrip_DrawQuads(const Vec3WA *points, int count, int index, int mask, int color, int edgeColor, float width)
{
    if (count == 1)
        return;
    Vec3WA t, eye, target, dir, nn, cr, e, s, cr2, e2, s2;
    GameCamera *camera = g_Camera;
    t.x = camera->target.x;
    t.y = camera->target.y;
    t.z = camera->target.z;
    target = t;
    t.x = camera->eye.x;
    t.y = camera->eye.y;
    t.z = camera->eye.z;
    eye = t;
    Sub(t, target, eye);
    dir = t;
    int i;
    int vertexCount = count * 2 - 2;
    float step = width / (float)(count - 1);
    float k = width;
    vertexCount += 2;
    int size = vertexCount * sizeof(TexColorVertex);
    TexColorVertex *verts = (TexColorVertex *)sceGuGetMemory(size);
    TexColorVertex *vertex = verts;
    for (int i = 0; i < count; i++) {
        const Vec3WA *a, *b;
        if (i == count - 1) {
            int ia = (index - 1 - i) & (mask - 1), ib = (index - i) & (mask - 1);
            const Vec3WA *z = &points[ia];
            b = &points[ib];
            a = z;
        } else {
            int ia = (index - 1 - i) & (mask - 1), ib = (index - 2 - i) & (mask - 1);
            a = (const Vec3WA *)((const char *)points + ia * 16);
            b = (const Vec3WA *)((const char *)points + ib * 16);
        }
        Sub(e, *a, *b);
        Vfpu_Vec3Cross(&cr, &e, &dir);
        nn = cr;
        Normalize(cr, nn);
        nn = cr;
        *(Vec3 *)&vertex->x = *(const Vec3 *)a;
        vertex->color = color;
        TexColorVertex *v2 = vertex + 1;
        Vec3 *q = (Vec3 *)&v2->x;
        float kk = k;
        Vec3WA *p2 = &s;
        Scale(s, nn, kk);
        Add(e, *a, s);
        *q = *(const Vec3 *)&e;
        v2->color = edgeColor;
        vertex = v2;
        vertex++;
        k -= step;
    }
    int nv = vertexCount;
    int ty = GU_TRIANGLE_STRIP;
    sceGuDrawArray(ty, (void *)GU_VERTEX_TEXTURED, nv, 0, verts);
    verts = (TexColorVertex *)sceGuGetMemory(vertexCount * sizeof(TexColorVertex));
    vertex = verts;
    for (i = 0; i < count; i++) {
        const Vec3WA *a, *b;
        if (i == count - 1) {
            int ia = (index - 1 - i) & (mask - 1), ib = (index - i) & (mask - 1);
            a = &points[ia];
            b = &points[ib];
        } else {
            int ia = (index - 1 - i) & (mask - 1), ib = (index - 2 - i) & (mask - 1);
            a = (const Vec3WA *)((const char *)points + (ia) * 16);
            b = (const Vec3WA *)((const char *)points + (ib) * 16);
        }
        Sub(e2, *a, *b);
        Vfpu_Vec3Cross(&cr2, &e2, &dir);
        nn = cr2;
        Normalize(cr2, nn);
        nn = cr2;
        *(Vec3 *)&vertex->x = *(const Vec3 *)a;
        vertex->color = color;
        TexColorVertex *v2 = vertex + 1;
        Vec3 *q = (Vec3 *)&v2->x;
        Vec3WA *p2 = &s2;
        Scale(s2, nn, -width);
        Add(e2, *a, s2);
        *q = *(const Vec3 *)&e2;
        v2->color = edgeColor;
        vertex = v2;
        vertex++;
        width -= step;
    }
    sceGuDrawArray(GU_TRIANGLE_STRIP, (void *)GU_VERTEX_TEXTURED, vertexCount, 0, verts);
}
