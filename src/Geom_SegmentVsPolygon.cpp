#include "game/vec_copy.h"
#include "game/vec.h"

extern "C" { void Vfpu_Vec3Sub(Vec3Copy *, const Vec3WA *, const Vec3WA *); void Vfpu_Vec3Add(Vec3Copy *, const Vec3WA *, const Vec3WA *); void Vfpu_Vec3Scale(Vec3Copy *, const Vec3WA *, float); float Vfpu_Sqrtf(float); float func_08998954(const Vec3WA *, const Vec3WA *); void func_08998984(Vec3WA *, const Vec3WA *, const Vec3WA *); }
inline void Copy(Vec3WA &o, const Vec3Copy &r) { o.x = r.x; o.y = r.y; o.z = r.z; }
inline void Sub(Vec3WA &o, const Vec3WA &a, const Vec3WA &b) { Vec3Copy r; Vfpu_Vec3Sub(&r, &a, &b); Copy(o, r); }
inline void Add(Vec3WA &o, const Vec3WA &a, const Vec3WA &b) { Vec3Copy r; Vfpu_Vec3Add(&r, &a, &b); Copy(o, r); }
inline void Mul(Vec3WA &o, const Vec3WA &a, float k) { Vec3Copy r; Vfpu_Vec3Scale(&r, &a, k); Copy(o, r); }
inline float Len(const Vec3WA &v) { return Vfpu_Sqrtf(v.x * v.x + v.y * v.y + v.z * v.z); }
extern "C" int Geom_SegmentVsPolygon(Vec3Copy *out, const Vec3WA *a, const Vec3WA *b, const Vec3WA *tri, const Vec3WA *n, int cnt)
{
    Vec3WA ac, pt, ab, dir, hit, c, e, f;
    Vec3WA *pp = &pt;
    Sub(ab, *b, *a);
    float d = func_08998954(n, &ab);
    if (d == 0.0f) return 0;
    Sub(ac, tri[0], *a);
    Mul(pt, ab, func_08998954(n, &ac) / d);
    dir = pt;
    if (func_08998954(&ab, &dir) < 0.0f) return 0;
    float l = Len(dir);
    if (Len(ab) < l) return 0;
    Add(pt, *a, dir);
    hit = pt;
    for (int i = 0; i < cnt; i++) {
        int j = 0;
        if (i != cnt - 1) j = i + 1;
        Sub(e, tri[i], tri[j]);
        Vec3WA *pe = &e;
        Sub(f, tri[i], hit);
        Vec3WA *pf = &f;
        func_08998984(&c, pe, &f);
        dir = c;
        if (func_08998954(n, &dir) < -0.0001f) return 0;
    }
    out->x = hit.x;
    out->y = hit.y;
    out->z = hit.z;
    out->w = l;
    return 1;
}
