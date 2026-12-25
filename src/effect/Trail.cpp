#include "game/trail.h"
#include "game/color.h"
#include "game/effect_heap_funcs.h"
#include "game/psp_funcs.h"
#include "game/trail_funcs.h"
#include "game/vec.h"
#include "game/vfpu_funcs.h"

struct VE {
    char pad[0x1C];
    unsigned char f;
    char p[3];
};

int Trail_CountActive(Trail *trail)
{
    int count = 0;
    for (unsigned i = 0; i < trail->count; i++)
        if (((struct VE *)trail->segments)[i].f)
            count++;
    return count;
}

typedef struct Seg {
    float a[3];
    float b[3];
    float len;
    unsigned char on;
} Seg;

typedef struct TrailView {
    float pos[3];
    char pad[8];
    unsigned char a;
} TrailView;

int Trail_BuildVertices(Trail *trail, TrailView *out, Rgba *rgba, int arg3)
{
    float invLen = 0.0f;
    int count = 0;
    unsigned int i;
    for (i = 0; i < trail->count; i++) {
        if (((Seg *)trail->segments)[i].on) {
            invLen = 1.0f / ((Seg *)trail->segments)[i].len;
            break;
        }
    }
    for (i = 0; i < trail->count; i++) {
        if (((Seg *)trail->segments)[i].on) {
            unsigned char alpha;
            sceVfpuMemcpy((unsigned int *)&out[count], (const unsigned int *)(((Seg *)trail->segments)[i].a), 12);
            Vfpu_Vec3Sub(&out[count + 1], ((Seg *)trail->segments)[i].a, ((Seg *)trail->segments)[i].b);
            alpha = rgba->a * (1.0f - ((Seg *)trail->segments)[i].len * invLen);
            out[count].a = alpha;
            out[count + 1].a = alpha;
            count += 2;
        }
    }
    return count;
}

template <class Trail> struct R {
    Trail *p;

    R() {}

    R(Trail *q) : p(q) {}
};

struct I {
    int v;

    I(int x) : v(x) {}
};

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
        rt.p->segments = segments;
        sceVfpuMemset((unsigned char *)segments, 0, size);
        sceVfpuMemcpy((unsigned int *)&rt.p->axis, (const unsigned int *)rv.p, sizeof(Vec3));
        trail = rt.p;
        trail->count = rn.v;
    }
    return trail;
}

void Trail_Delete(Trail *trail)
{
    if (!(((int)trail->segments) == 0)) {
        EffectHeap_Free(trail->segments);
        trail->segments = (void *)0;
    }
    if (!(trail == 0)) {
        EffectHeap_Free(trail);
    }
}

int Trail_IsDone(Trail *trail)
{
    return ((unsigned int)(trail->flags & 0x2) >> 1);
}

void Trail_MarkDirty(Trail *trail)
{
    trail->flags = (trail->flags | 0x1);
}

typedef struct E {
    char p[0x1C];
    unsigned char on;
    char p2[3];
} E;

void Trail_DropOldest(Trail *trail, float arg1)
{
    unsigned int i;
    if (!(trail->flags & 4))
        trail->flags |= 4;
    if (Trail_CountActive(trail) < 2) {
        trail->flags |= 2;
        return;
    }
    for (i = 0; i < trail->count; i++) {
        if (((E *)trail->segments)[i].on) {
            ((E *)trail->segments)[i].on = 0;
            break;
        }
    }
}

void Trail_Draw(
    void *trail, float width, float maxLen, unsigned char count, int matrix, unsigned char type, void *color)
{
    Trail_AddPoint((Trail *)trail, (float *)matrix, width, maxLen);
    Trail_DrawStrip((Trail *)trail, type, count, (unsigned char *)color);
}

struct Vtx {
    Vec3 pos;
    float u, v;
    unsigned char a;
};

struct G16 {
    unsigned c;
    Vec3 pos;
};

struct G24 {
    float u, v;
    unsigned c;
    Vec3 pos;
};

inline unsigned Col(unsigned char *color)
{
    unsigned result = color[1] << 8 | color[0];
    result |= color[3] << 24;
    result |= color[2] << 16;
    return result;
}

inline unsigned Col2(unsigned char *color)
{
    unsigned result = color[1] << 16 | color[0];
    result |= color[3] << 24;
    result |= color[2] << 16;
    return result;
}

void Trail_DrawStrip(Trail *trail, unsigned char type, unsigned char count, unsigned char *color)
{
    Mat4A identity;
    int i;
    G24 *verts;
    if (Trail_CountActive(trail) < 2 || count <= 0 || color[3] == 0)
        return;
    Vtx *vertex = (Vtx *)EffectHeap_New(trail->count * 48);
    if (vertex) {
        sceGuDisable(5);
        Vfpu_Mat4Identity(&identity);
        sceGuSetMatrix(2, &identity);
        switch (type) {
        case 0: {
            int vertexCount = Trail_BuildVertices(trail, (TrailView *)vertex, (Rgba *)color, count);
            G16 *verts = (G16 *)sceGuGetMemory(vertexCount * sizeof(G16));
            int last = vertexCount - 2;
            for (i = 0; i < vertexCount; i++) {
                verts[i].c = Col(color);
                verts[i].pos = vertex[i].pos;
            }
            sceGuDrawArray(4, (void *)0x19C, last, 0, verts);
            break;
        }
        case 1: {
            int vertexCount = Trail_BuildTexVertices(trail, (TrailView *)vertex, (Rgba *)color, count);
            verts = (G24 *)sceGuGetMemory(vertexCount * sizeof(G24));
            int last = vertexCount - 2;
            for (i = 0; i < vertexCount; i++) {
                verts[i].u = vertex[i].u;
                verts[i].v = vertex[i].v;
                verts[i].c = Col2(color);
                verts[i].pos = vertex[i].pos;
            }
            sceGuDrawArray(4, (void *)0x19F, last, 0, verts);
            break;
        }
        case 2: {
            int vertexCount = Trail_BuildTexVertices(trail, (TrailView *)vertex, (Rgba *)color, count);
            verts = (G24 *)sceGuGetMemory(vertexCount * sizeof(G24));
            for (i = 0; i < vertexCount; i++) {
                verts->u = vertex->u;
                verts->v = vertex->v;
                verts->c = Col(color);
                verts->pos = vertex->pos;
            }
            sceGuDrawArray(4, (void *)0x19F, vertexCount, 0, verts);
            break;
        }
        }
    }
    EffectHeap_Free(vertex);
}
