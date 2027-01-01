#include "game/ref.h"
#include "game/addr.h"
#include "game/trail.h"
#include "game/color.h"
#include "game/effect_heap_funcs.h"
#include "game/gfx_vertex.h"
#include "game/mat4_funcs.h"
#include "game/psp_funcs.h"
#include "game/trail_funcs.h"
#include "game/vec.h"
#include "game/vec3_funcs.h"
#include "game/vfpu_funcs.h"
#include "game/gu.h"

int Trail_CountActive(Trail *trail)
{
    int count = 0;
    for (unsigned i = 0; i < trail->count; i++)
        if (trail->segments[i].active)
            count++;
    return count;
}

#ifdef CCC_BIG_ENDIAN
// A particle has its color as bytes, red first.
typedef struct ParticleColor {
    unsigned char r, g, b, a;
} ParticleColor;
#else
typedef Rgba ParticleColor;
#endif

struct TrailView {
    Vec3 pos;
    float u;
    float v;
    unsigned char a;
};

int Trail_BuildVertices(Trail *trail, TrailView *out, ParticleColor *rgba, int arg3)
{
    float invLen = 0.0f;
    int count = 0;
    unsigned int i;
    for (i = 0; i < trail->count; i++) {
        if (trail->segments[i].active) {
            invLen = 1.0f / trail->segments[i].length;
            break;
        }
    }
    for (i = 0; i < trail->count; i++) {
        if (trail->segments[i].active) {
            unsigned char alpha;
            sceVfpuMemcpy((unsigned int *)&out[count], (const unsigned int *)&trail->segments[i].a, 12);
            Vfpu_Vec3Sub(&out[count + 1], &trail->segments[i].a, &trail->segments[i].b);
            alpha = rgba->a * (1.0f - trail->segments[i].length * invLen);
            out[count].a = alpha;
            out[count + 1].a = alpha;
            count += 2;
        }
    }
    return count;
}

template <class Trail> struct R {
    REF(Trail) p;

    R() {}

    R(Trail *q) : p(q) {}
};

struct I {
    int v;

    I(int x) : v(x) {}
};

int Trail_BuildTexVertices(Trail *trail, TrailView *out, ParticleColor *color, int arg3)
{
    float invLength = 1.0f / trail->length;
    float invAge = 0.0f;
    unsigned int i;
    int total = 0;
    for (i = 0; i < trail->count; i++) {
        if (trail->segments[i].active) {
            invAge = 1.0f / trail->segments[i].length;
            break;
        }
    }
    for (i = 0; i < trail->count; i++) {
        if (trail->segments[i].active) {
            unsigned char alpha;
            float u;
            sceVfpuMemcpy((unsigned int *)&out[total].pos, (const unsigned int *)&trail->segments[i].a, 0xC);
            Vfpu_Vec3Sub(&out[total + 1].pos, &trail->segments[i].a, &trail->segments[i].b);
            alpha = (unsigned char)(int)((float)color->a * (1.0f - trail->segments[i].length * invAge));
            out[total].a = alpha;
            out[total + 1].a = alpha;
            u = trail->segments[i].length * invLength;
            out[total].v = 0.0f;
            out[total + 1].v = 1.0f;
            out[total].u = u;
            out[total + 1].u = u;
            total += 2;
        }
    }
    return total;
}

Trail *Trail_New(int count, const Vec3 *axis)
{
    R<Trail> rt;
    R<const Vec3> rv(axis);
    I rn(count);
    Trail *trail;
    trail = (Trail *)EffectHeap_New(sizeof(Trail));
    rt.p = trail;
    sceVfpuMemset((unsigned char *)trail, 0, sizeof(Trail));
    trail = rt.p;
    axis = rv.p;
    count = rn.v;
    if (trail) {
        unsigned int size;
        void *segments;
        rn.v = count;
        rv.p = axis;
        size = count * 32;
        rt.p = trail;
        segments = EffectHeap_New(size);
        rt.p->segments = (TrailSegment *)segments;
        sceVfpuMemset((unsigned char *)segments, 0, size);
        sceVfpuMemcpy((unsigned int *)&rt.p->axis, (const unsigned int *)rv.p, sizeof(Vec3));
        trail = rt.p;
        trail->count = rn.v;
    }
    return trail;
}

void Trail_Delete(Trail *trail)
{
    if (trail->segments) {
        EffectHeap_Free(trail->segments);
        trail->segments = 0;
    }
    if (trail) {
        EffectHeap_Free(trail);
    }
}

int Trail_IsDone(Trail *trail)
{
    return ((unsigned int)(trail->flags & TRAIL_DONE) >> 1);
}

void Trail_MarkDirty(Trail *trail)
{
    trail->flags = (trail->flags | TRAIL_MOVED);
}

void Trail_DropOldest(Trail *trail, float arg1)
{
    unsigned int i;
    if (!(trail->flags & TRAIL_SHRINKING))
        trail->flags |= TRAIL_SHRINKING;
    if (Trail_CountActive(trail) < 2) {
        trail->flags |= TRAIL_DONE;
        return;
    }
    for (i = 0; i < trail->count; i++) {
        if (trail->segments[i].active) {
            trail->segments[i].active = 0;
            break;
        }
    }
}

void Trail_Draw(void *trail, unsigned char count, Addr matrix, int typeArg, void *color, float width, float maxLen)
{
    unsigned char type = typeArg;
    Trail_AddPoint((Trail *)trail, (float *)matrix, width, maxLen);
    Trail_DrawStrip((Trail *)trail, type, count, (unsigned char *)color);
}

inline unsigned Col(unsigned char *color)
{
    unsigned result = color[1] << 8 | color[0];
    result |= color[3] << 24;
    result |= color[2] << 16;
    return result;
}

inline unsigned Col2(unsigned char *color)
{
    // Original bug: green goes into the byte of blue.
    unsigned result = color[1] << 16 | color[0];
    result |= color[3] << 24;
    result |= color[2] << 16;
    return result;
}

void Trail_DrawStrip(Trail *trail, unsigned char type, unsigned char count, unsigned char *color)
{
    Mat4A identity;
    int i;
    TexColorVertex *verts;
    if (Trail_CountActive(trail) < 2 || count <= 0 || color[3] == 0)
        return;
    TrailVertex *vertex = (TrailVertex *)EffectHeap_New(trail->count * 48);
    if (vertex) {
        sceGuDisable(GU_CULL_FACE);
        Vfpu_Mat4Identity(&identity);
        sceGuSetMatrix(GU_MATRIX_WORLD, &identity);
        switch (type) {
        case 0: {
            int vertexCount = Trail_BuildVertices(trail, (TrailView *)vertex, (ParticleColor *)color, count);
            ColorVertex *verts = (ColorVertex *)sceGuGetMemory(vertexCount * sizeof(ColorVertex));
            int last = vertexCount - 2;
            for (i = 0; i < vertexCount; i++) {
                verts[i].color = Col(color);
                *(Vec3 *)&verts[i].x = vertex[i].pos;
            }
            sceGuDrawArray(GU_TRIANGLE_STRIP, (void *)(GU_VERTEX_COLOR | GU_VERTEX_POS), last, 0, verts);
            break;
        }
        case 1: {
            int vertexCount = Trail_BuildTexVertices(trail, (TrailView *)vertex, (ParticleColor *)color, count);
            verts = (TexColorVertex *)sceGuGetMemory(vertexCount * sizeof(TexColorVertex));
            int last = vertexCount - 2;
            for (i = 0; i < vertexCount; i++) {
                verts[i].u = vertex[i].u;
                verts[i].v = vertex[i].v;
                verts[i].color = Col2(color);
                *(Vec3 *)&verts[i].x = vertex[i].pos;
            }
            sceGuDrawArray(GU_TRIANGLE_STRIP, (void *)GU_VERTEX_TEXTURED, last, 0, verts);
            break;
        }
        case 2: {
            int vertexCount = Trail_BuildTexVertices(trail, (TrailView *)vertex, (ParticleColor *)color, count);
            verts = (TexColorVertex *)sceGuGetMemory(vertexCount * sizeof(TexColorVertex));
            for (i = 0; i < vertexCount; i++) {
                // Original bug: every round writes the first vertex only.
                verts->u = vertex->u;
                verts->v = vertex->v;
                verts->color = Col(color);
                *(Vec3 *)&verts->x = vertex->pos;
            }
            sceGuDrawArray(GU_TRIANGLE_STRIP, (void *)GU_VERTEX_TEXTURED, vertexCount, 0, verts);
            break;
        }
        }
    }
    EffectHeap_Free(vertex);
}

void Trail_AddPoint(Trail *trail, float *matrix, float width, float maxLen)
{
    float dist = 0.0f;
    Vec3 dir = {0.0f, 1.0f, 0.0f};
    int last = 0;
    int i;
    if (trail->flags & TRAIL_MOVED) {
        Vec3 pos;
        pos.x = matrix[12];
        pos.y = matrix[13];
        pos.z = matrix[14];
        float *mat = matrix;
        trail->flags &= ~TRAIL_MOVED;
        int activeCount = Trail_CountActive(trail);
        if (activeCount != 0) {
            for (i = trail->count - 1; i >= 0; i--) {
                if (trail->segments[i].active) {
                    dist = Vec3_DistanceSq(&pos, &trail->segments[i].a);
                    last = i;
                    break;
                }
            }
            if (dist == 0.0f) {
                for (i = 0; (unsigned int)i < (unsigned int)trail->count; i++) {
                    if (trail->segments[i].active) {
                        sceVfpuMemset((unsigned char *)&trail->segments[i], 0, sizeof(TrailSegment));
                        break;
                    }
                }
                return;
            }
        }
        Mat4_TransformDir((float *)&dir, (const float *)&trail->axis, mat);
        Vfpu_Vec3Normalize(&dir, &dir);
        Vfpu_Vec3Scale(&dir, &dir, width);
        TrailSegment *cur;
        if (activeCount == 0) {
            cur = &trail->segments[0];
        } else {
            if ((unsigned int)(last + 1) >= (unsigned int)trail->count)
                return;
            cur = &trail->segments[last + 1];
        }
        cur->b = dir;
        cur->a = pos;
        cur->active = 1;
        if (activeCount + 1 < 2)
            return;
        TrailSegment *next = &trail->segments[last + 1];
        TrailSegment *seg = next - 1;
        dist = (dist == 0.0f) ? Vec3_Distance(&next->a, &seg->a) : Vfpu_Sqrtf(dist);
        maxLen *= 0.5f;
        for (;;) {
            if (seg->length + dist > maxLen) {
                float over = seg->length + dist - maxLen;
                Vec3 delta;
                Vfpu_Vec3Sub(&delta, &seg[1].a, &seg->a);
                Vfpu_Vec3Normalize(&delta, &delta);
                Vfpu_Vec3Scale(&delta, &delta, over);
                Vfpu_Vec3Add(&delta, &seg->a, &delta);
                seg->a = delta;
                seg->length = maxLen;
                for (i = 0; (unsigned int)i < (unsigned int)trail->count; i++) {
                    if (&trail->segments[i] >= seg)
                        break;
                    trail->segments[i].active = 0;
                }
                break;
            }
            seg->length += dist;
            if (seg == trail->segments)
                break;
            seg--;
        }
        for (i = trail->count - 1; i >= 0; i--) {
            if (trail->segments[i].active) {
                trail->length = trail->segments[i].length;
            }
        }
    }
}
