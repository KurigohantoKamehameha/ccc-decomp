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

int Trail_CountActive(Trail *v)
{
    int c = 0;
    for (unsigned i = 0; i < v->count; i++)
        if (((struct VE *)v->segments)[i].f)
            c++;
    return c;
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

int Trail_BuildVertices(Trail *t, TrailView *v, Rgba *rgba, int arg3)
{
    float inv = 0.0f;
    int cnt = 0;
    unsigned int i;
    for (i = 0; i < t->count; i++) {
        if (((Seg *)t->segments)[i].on) {
            inv = 1.0f / ((Seg *)t->segments)[i].len;
            break;
        }
    }
    for (i = 0; i < t->count; i++) {
        if (((Seg *)t->segments)[i].on) {
            unsigned char a;
            sceVfpuMemcpy((unsigned int *)&v[cnt], (const unsigned int *)(((Seg *)t->segments)[i].a), 12);
            Vfpu_Vec3Sub(&v[cnt + 1], ((Seg *)t->segments)[i].a, ((Seg *)t->segments)[i].b);
            a = rgba->a * (1.0f - ((Seg *)t->segments)[i].len * inv);
            v[cnt].a = a;
            v[cnt + 1].a = a;
            cnt += 2;
        }
    }
    return cnt;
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

Trail *Trail_New(int n, const Vec3 *v)
{
    R<Trail> rt;
    R<const Vec3> rv(v);
    I rn(n);
    Trail *t;
    t = (Trail *)EffectHeap_New(sizeof(Trail));
    rt.p = t;
    sceVfpuMemset((unsigned char *)t, 0, sizeof(Trail));
    t = rt.p;
    v = rv.p;
    n = rn.v;
    if (t) {
        unsigned int sz;
        void *b;
        rn.v = n;
        rv.p = v;
        sz = n * 32;
        rt.p = t;
        b = EffectHeap_New(sz);
        rt.p->segments = b;
        sceVfpuMemset((unsigned char *)b, 0, sz);
        sceVfpuMemcpy((unsigned int *)&rt.p->axis, (const unsigned int *)rv.p, sizeof(Vec3));
        t = rt.p;
        t->count = rn.v;
    }
    return t;
}

void Trail_Delete(Trail *p0)
{
    if (!(((int)p0->segments) == 0)) {
        EffectHeap_Free(p0->segments);
        p0->segments = (void *)(0);
    }
    if (!(p0 == 0)) {
        EffectHeap_Free(p0);
    }
    return;
}

int Trail_IsDone(Trail *p0)
{
    return ((unsigned int)(p0->flags & 0x2) >> 1);
}

void Trail_MarkDirty(Trail *p0)
{
    p0->flags = (p0->flags | 0x1);
}

typedef struct E {
    char p[0x1C];
    unsigned char on;
    char p2[3];
} E;

void Trail_DropOldest(Trail *s, float arg1)
{
    unsigned int i;
    if (!(s->flags & 4))
        s->flags |= 4;
    if (Trail_CountActive(s) < 2) {
        s->flags |= 2;
        return;
    }
    for (i = 0; i < s->count; i++) {
        if (((E *)s->segments)[i].on) {
            ((E *)s->segments)[i].on = 0;
            break;
        }
    }
}

void Trail_Draw(void *o, float x, float y, unsigned char a, int b, unsigned char c, void *d)
{
    Trail_AddPoint((Trail *)o, (float *)b, x, y);
    Trail_DrawStrip((Trail *)o, c, a, (unsigned char *)d);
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

inline unsigned Col(unsigned char *c)
{
    unsigned r = c[1] << 8 | c[0];
    r |= c[3] << 24;
    r |= c[2] << 16;
    return r;
}

inline unsigned Col2(unsigned char *c)
{
    unsigned r = c[1] << 16 | c[0];
    r |= c[3] << 24;
    r |= c[2] << 16;
    return r;
}

void Trail_DrawStrip(Trail *o, unsigned char type, unsigned char n, unsigned char *c)
{
    Mat4A m;
    int i;
    G24 *g;
    if (Trail_CountActive(o) < 2 || n <= 0 || c[3] == 0)
        return;
    Vtx *v = (Vtx *)EffectHeap_New(o->count * 48);
    if (v) {
        sceGuDisable(5);
        Vfpu_Mat4Identity(&m);
        sceGuSetMatrix(2, &m);
        switch (type) {
        case 0: {
            int cnt = Trail_BuildVertices(o, (TrailView *)v, (Rgba *)c, n);
            G16 *g = (G16 *)sceGuGetMemory(cnt * sizeof(G16));
            int last = cnt - 2;
            for (i = 0; i < cnt; i++) {
                g[i].c = Col(c);
                g[i].pos = v[i].pos;
            }
            sceGuDrawArray(4, (void *)0x19C, last, 0, g);
            break;
        }
        case 1: {
            int cnt = Trail_BuildTexVertices(o, (TrailView *)v, (Rgba *)c, n);
            g = (G24 *)sceGuGetMemory(cnt * sizeof(G24));
            int last = cnt - 2;
            for (i = 0; i < cnt; i++) {
                g[i].u = v[i].u;
                g[i].v = v[i].v;
                g[i].c = Col2(c);
                g[i].pos = v[i].pos;
            }
            sceGuDrawArray(4, (void *)0x19F, last, 0, g);
            break;
        }
        case 2: {
            int cnt = Trail_BuildTexVertices(o, (TrailView *)v, (Rgba *)c, n);
            g = (G24 *)sceGuGetMemory(cnt * sizeof(G24));
            for (i = 0; i < cnt; i++) {
                g->u = v->u;
                g->v = v->v;
                g->c = Col(c);
                g->pos = v->pos;
            }
            sceGuDrawArray(4, (void *)0x19F, cnt, 0, g);
            break;
        }
        }
    }
    EffectHeap_Free(v);
}
