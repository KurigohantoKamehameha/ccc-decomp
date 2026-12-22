struct V3 { float x, y, z; };
struct __attribute__((aligned(16))) Vec { float x, y, z, w; Vec() {} Vec(const Vec &o) : x(o.x), y(o.y), z(o.z) {} Vec &operator=(const Vec &o) { x = o.x; y = o.y; z = o.z; return *this; } };
struct __attribute__((aligned(16))) P { float x, y, z; int w; };
struct Vtx { float u, v; int col; V3 p; };
struct G { char p0[0x330]; float ex, ey, ez, ew; float ax, ay, az, aw; };
extern "C" { extern G *D_08A27468; void Vfpu_Vec3Sub(Vec *, const P *, const P *); void Vfpu_Vec3Add(Vec *, const P *, const P *); void Vfpu_Vec3Scale(Vec *, const P *, float); void Vfpu_Vec3Normalize(Vec *, const P *); void func_08998984(P *, const P *, const P *); void *sceGuGetMemory(int); void sceGuDrawArray(int, int, int, const void *, const void *); }
inline void Copy(P &o, const Vec &r) { o.x = r.x; o.y = r.y; o.z = r.z; }
inline void Sub(P &o, const P &a, const P &b) { Vec r; Vfpu_Vec3Sub(&r, &a, &b); Copy(o, r); }
inline void Add(P &o, const P &a, const P &b) { Vec r; Vfpu_Vec3Add(&r, &a, &b); Copy(o, r); }
inline void Mul(P &o, const P &a, float k) { Vec r; Vfpu_Vec3Scale(&r, &a, k); Copy(o, r); }
inline void Nrm(P &o, const P &a) { Vec r; Vfpu_Vec3Normalize(&r, &a); Copy(o, r); }
extern "C" void func_088F9320(const P *pts, int n, int idx, int mask, int c1, int c2, float w)
{
    if (n == 1) return;
    P t, at, eye, dir, nn, cr, e, s, cr2, e2, s2;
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
        const P *a, *b;
        if (i == n - 1) { int ia = (idx - 1 - i) & (mask - 1), ib = (idx - i) & (mask - 1); const P *z = &pts[ia]; b = &pts[ib]; a = z; }
        else { int ia = (idx - 1 - i) & (mask - 1), ib = (idx - 2 - i) & (mask - 1); a = (const P *)((const char *)pts + ia * 16); b = (const P *)((const char *)pts + ib * 16); }
        Sub(e, *a, *b);
        func_08998984(&cr, &e, &dir);
        nn = cr;
        Nrm(cr, nn);
        nn = cr;
        v->p = *(const V3 *)a;
        v->col = c1;
        Vtx *v2 = v + 1;
        V3 *q = &v2->p;
        float kk = k;
        P *p2 = &s;
        Mul(s, nn, kk);
        Add(e, *a, s);
        *q = *(const V3 *)&e;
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
        const P *a, *b;
        if (i == n - 1) { int ia = (idx - 1 - i) & (mask - 1), ib = (idx - i) & (mask - 1); a = &pts[ia]; b = &pts[ib]; }
        else { int ia = (idx - 1 - i) & (mask - 1), ib = (idx - 2 - i) & (mask - 1); a = (const P *)((const char *)pts + (ia) * 16); b = (const P *)((const char *)pts + (ib) * 16); }
        Sub(e2, *a, *b);
        func_08998984(&cr2, &e2, &dir);
        nn = cr2;
        Nrm(cr2, nn);
        nn = cr2;
        v->p = *(const V3 *)a;
        v->col = c1;
        Vtx *v2 = v + 1;
        V3 *q = &v2->p;
        P *p2 = &s2;
        Mul(s2, nn, -w);
        Add(e2, *a, s2);
        *q = *(const V3 *)&e2;
        v2->col = c2;
        v = v2;
        v++;
        w -= step;
    }
    sceGuDrawArray(4, 0x19F, cnt, 0, vb);
}
