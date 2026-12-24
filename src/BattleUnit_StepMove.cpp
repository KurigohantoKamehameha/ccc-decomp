#include "game/battle_unit.h"

extern "C" {
void Vfpu_Vec3Sub(Vec3WA *, const Vec3WA *, const Vec3WA *); void Vfpu_Vec3Add(Vec3WA *, const Vec3WA *, const Vec3WA *); void Vfpu_Vec3Scale(Vec3WA *, const Vec3WA *, float); void Vfpu_Vec3Normalize(Vec3WA *, const Vec3WA *);
void Vec3_RotateY(Vec3WA *, float, const Vec3WA *);
}
inline void Copy(Vec3WA &o, const Vec3WA &r) { o.x = r.x; o.y = r.y; o.z = r.z; }
inline void Add(Vec3WA &o, const Vec3WA &a, const Vec3WA &b) { const Vec3WA *q = &b; Vec3WA r; Vfpu_Vec3Add(&r, &a, q); Copy(o, r); }
inline void Sub(Vec3WA &o, const Vec3WA &a, const Vec3WA &b) { Vec3WA r; Vfpu_Vec3Sub(&r, &a, &b); Copy(o, r); }
inline void Mul(Vec3WA &o, const Vec3WA &a, float k) { const Vec3WA *q = &a; Vec3WA r; Vfpu_Vec3Scale(&r, q, k); Copy(o, r); }

inline void HalfD(Vec3WA &o, const Vec3WA &a, int m) { const Vec3WA *q = &a; Vec3WA r; float k = (float)(m / 2); Vfpu_Vec3Scale(&r, q, 1.0f / k); Copy(o, r); }
inline void Half(Vec3WA &o, const Vec3WA &a, int m) { const Vec3WA *q = &a; Vec3WA r; m /= 2; Vfpu_Vec3Scale(&r, q, (float)m); Copy(o, r); }
inline void Rot(Vec3WA &q, const Vec3WA &a, const Vec3WA &b, float k, Vec3WA &n) { Vec3WA *w = &q; Sub(n, a, b); Vec3_RotateY(w, k, &n); }
extern "C" int BattleUnit_StepMove(BattleUnit *s, int mode, int n)
{
    Vec3WA p, a, b, c, d, e, q;
    Vec3WA *pp = &p, *pe = &e;
    if (n < s->moveTime)
        return 1;
    switch (mode) {
    case 0:
        Sub(c, s->moveTarget, s->moveStart);
        Mul(b, c, (float)s->moveTime);
        Mul(a, b, 1.0f / (float)n);
        Add(p, s->moveStart, a);
        s->position = p;
        break;
    case 1:
        Sub(a, s->moveTarget, s->moveStart);
        Half(b, a, (n + n - s->moveTime + 1) * s->moveTime);
        HalfD(c, b, (n + 1) * n);
        Add(p, s->moveStart, c);
        s->position = p;
        break;
    case 2:
        Sub(a, s->moveTarget, s->moveStart);
        Half(b, a, (s->moveTime - 1) * s->moveTime);
        HalfD(c, b, (n - 1) * n);
        Add(p, s->moveStart, c);
        s->position = p;
        break;
    case 3:
    case 4:
        float k = 20.0f / (float)n * 0.01745329252f;
        if (mode == 3)
            k = -k;
        Rot(q, s->position, s->moveTarget, k, d);
        Add(e, q, s->moveTarget);
        s->position = e;
        break;
    }
    int t = s->moveTime;
    int r = t >= n;
    s->moveTime = t + 1;
    return r;
}
