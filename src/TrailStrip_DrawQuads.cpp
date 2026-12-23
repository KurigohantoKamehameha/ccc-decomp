#include "game/vec.h"

struct __attribute__((aligned(16))) Vec { float x, y, z, w; Vec() {} Vec(const Vec &o) : x(o.x), y(o.y), z(o.z) {} Vec &operator=(const Vec &o) { x = o.x; y = o.y; z = o.z; return *this; } };
struct Vtx { float u, v; int col; Vec3 p; };
struct G { char p0[0x330]; float ex, ey, ez, ew; float ax, ay, az, aw; };
extern "C" { extern G *D_08A27468; void Vfpu_Vec3Sub(Vec *, const Vec3WA *, const Vec3WA *); void Vfpu_Vec3Add(Vec *, const Vec3WA *, const Vec3WA *); void Vfpu_Vec3Scale(Vec *, const Vec3WA *, float); void Vfpu_Vec3Normalize(Vec *, const Vec3WA *); void func_08998984(Vec3WA *, const Vec3WA *, const Vec3WA *); void *sceGuGetMemory(int); void sceGuDrawArray(int, int, int, const void *, const void *); }
inline void Copy(Vec3WA &o, const Vec &r) { o.x = r.x; o.y = r.y; o.z = r.z; }
inline void Sub(Vec3WA &o, const Vec3WA &a, const Vec3WA &b) { Vec r; Vfpu_Vec3Sub(&r, &a, &b); Copy(o, r); }
inline void Add(Vec3WA &o, const Vec3WA &a, const Vec3WA &b) { Vec r; Vfpu_Vec3Add(&r, &a, &b); Copy(o, r); }
inline void Mul(Vec3WA &o, const Vec3WA &a, float k) { Vec r; Vfpu_Vec3Scale(&r, &a, k); Copy(o, r); }
inline void Nrm(Vec3WA &o, const Vec3WA &a) { Vec r; Vfpu_Vec3Normalize(&r, &a); Copy(o, r); }
extern "C" void TrailStrip_DrawQuads(const Vec3WA *pts, int n, int idx, int mask, int c1, int c2, float w)
{
    if (n == 1) return;
    Vec3WA t, at, eye, dir, nn, cr, e, s, cr2, e2, s2;
    G *g = D_08A27468;
    t.x = g->ex;
    t.y = g->ey;
    t.z = g->ez;
    eye = t;
    t.x = g->ax;
    t.y = g->ay;
    t.z = g->az;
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
        if (i == n - 1) { int ia = (idx - 1 - i) & (mask - 1), ib = (idx - i) & (mask - 1); const Vec3WA *z = &pts[ia]; b = &pts[ib]; a = z; }
        else { int ia = (idx - 1 - i) & (mask - 1), ib = (idx - 2 - i) & (mask - 1); a = (const Vec3WA *)((const char *)pts + ia * 16); b = (const Vec3WA *)((const char *)pts + ib * 16); }
        Sub(e, *a, *b);
        func_08998984(&cr, &e, &dir);
        nn = cr;
        Nrm(cr, nn);
        nn = cr;
        v->p = *(const Vec3 *)a;
        v->col = c1;
        Vtx *v2 = v + 1;
        Vec3 *q = &v2->p;
        float kk = k;
        Vec3WA *p2 = &s;
        Mul(s, nn, kk);
        Add(e, *a, s);
        *q = *(const Vec3 *)&e;
        v2->col = c2;
        v = v2;
        v++;
        k -= step;
    }
    int nv = cnt;
    int ty = 4;
    sceGuDrawArray(ty, 0x19F, nv, 0, vb);
    vb = (Vtx *)sceGuGetMemory(cnt * sizeof(Vtx));
    v = vb;
    for (i = 0; i < n; i++) {
        const Vec3WA *a, *b;
        if (i == n - 1) { int ia = (idx - 1 - i) & (mask - 1), ib = (idx - i) & (mask - 1); a = &pts[ia]; b = &pts[ib]; }
        else { int ia = (idx - 1 - i) & (mask - 1), ib = (idx - 2 - i) & (mask - 1); a = (const Vec3WA *)((const char *)pts + (ia) * 16); b = (const Vec3WA *)((const char *)pts + (ib) * 16); }
        Sub(e2, *a, *b);
        func_08998984(&cr2, &e2, &dir);
        nn = cr2;
        Nrm(cr2, nn);
        nn = cr2;
        v->p = *(const Vec3 *)a;
        v->col = c1;
        Vtx *v2 = v + 1;
        Vec3 *q = &v2->p;
        Vec3WA *p2 = &s2;
        Mul(s2, nn, -w);
        Add(e2, *a, s2);
        *q = *(const Vec3 *)&e2;
        v2->col = c2;
        v = v2;
        v++;
        w -= step;
    }
    sceGuDrawArray(4, 0x19F, cnt, 0, vb);
}
