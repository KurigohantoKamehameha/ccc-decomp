struct __attribute__((aligned(16))) V { float x, y, z; int w; V() {} V(const V &o) : x(o.x), y(o.y), z(o.z) {} };
extern "C" {
void Vfpu_Vec3Sub(V *, const V *, const V *); void Vfpu_Vec3Add(V *, const V *, const V *); void Vfpu_Vec3Scale(V *, const V *, float); void Vfpu_Vec3Normalize(V *, const V *);
void Vec3_RotateY(V *, float, const V *);
}
inline void Copy(V &o, const V &r) { o.x = r.x; o.y = r.y; o.z = r.z; }
inline void Add(V &o, const V &a, const V &b) { const V *q = &b; V r; Vfpu_Vec3Add(&r, &a, q); Copy(o, r); }
inline void Sub(V &o, const V &a, const V &b) { V r; Vfpu_Vec3Sub(&r, &a, &b); Copy(o, r); }
inline void Mul(V &o, const V &a, float k) { const V *q = &a; V r; Vfpu_Vec3Scale(&r, q, k); Copy(o, r); }
struct S { char pad0[0x30]; V f30; char pad40[0x60]; V fA0; V fB0; int fC0; char padC4[0xC]; };
inline void HalfD(V &o, const V &a, int m) { const V *q = &a; V r; float k = (float)(m / 2); Vfpu_Vec3Scale(&r, q, 1.0f / k); Copy(o, r); }
inline void Half(V &o, const V &a, int m) { const V *q = &a; V r; m /= 2; Vfpu_Vec3Scale(&r, q, (float)m); Copy(o, r); }
inline void Rot(V &q, const V &a, const V &b, float k, V &n) { V *w = &q; Sub(n, a, b); Vec3_RotateY(w, k, &n); }
extern "C" int BattleUnit_StepMove(S *s, int mode, int n)
{
    V p, a, b, c, d, e, q;
    V *pp = &p, *pe = &e;
    if (n < s->fC0)
        return 1;
    switch (mode) {
    case 0:
        Sub(c, s->fB0, s->fA0);
        Mul(b, c, (float)s->fC0);
        Mul(a, b, 1.0f / (float)n);
        Add(p, s->fA0, a);
        s->f30 = p;
        break;
    case 1:
        Sub(a, s->fB0, s->fA0);
        Half(b, a, (n + n - s->fC0 + 1) * s->fC0);
        HalfD(c, b, (n + 1) * n);
        Add(p, s->fA0, c);
        s->f30 = p;
        break;
    case 2:
        Sub(a, s->fB0, s->fA0);
        Half(b, a, (s->fC0 - 1) * s->fC0);
        HalfD(c, b, (n - 1) * n);
        Add(p, s->fA0, c);
        s->f30 = p;
        break;
    case 3:
    case 4:
        float k = 20.0f / (float)n * 0.01745329252f;
        if (mode == 3)
            k = -k;
        Rot(q, s->f30, s->fB0, k, d);
        Add(e, q, s->fB0);
        s->f30 = e;
        break;
    }
    int t = s->fC0;
    int r = t >= n;
    s->fC0 = t + 1;
    return r;
}
