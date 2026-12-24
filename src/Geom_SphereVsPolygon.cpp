#include "game/vec_copy.h"
#include "game/vec.h"

extern "C" {
double fabs(double);
void Vfpu_Vec3Sub(Vec3Copy *, const Vec3WA *, const Vec3WA *);
void Vfpu_Vec3Add(Vec3Copy *, const Vec3WA *, const Vec3WA *);
void Vfpu_Vec3Scale(Vec3Copy *, const Vec3WA *, float);
void Vfpu_Vec3Normalize(Vec3Copy *, const Vec3WA *);
void Vfpu_Vec4Scale(Vec4A *, const Vec4A *, float);
float Vfpu_Vec3Dot(const Vec3WA *, const Vec3WA *);
void Vfpu_Vec3Cross(Vec3WA *, const Vec3WA *, const Vec3WA *);
int Geom_SphereVsSegment(Vec4A *, const Vec3WA *, const Vec3WA *, const Vec3WA *, float, float);
}

inline void Copy(Vec3WA &o, const Vec3Copy &r)
{
    o.x = r.x;
    o.y = r.y;
    o.z = r.z;
}

inline void Sub(Vec3WA &o, const Vec3WA &a, const Vec3WA &b)
{
    Vec3Copy r;
    Vfpu_Vec3Sub(&r, &a, &b);
    Copy(o, r);
}

inline void Mul(Vec3WA &o, const Vec3WA &a, float k)
{
    Vec3Copy r;
    Vfpu_Vec3Scale(&r, &a, k);
    Copy(o, r);
}

inline void Nrm(Vec3WA &o, const Vec3WA &a)
{
    Vec3Copy r;
    Vfpu_Vec3Normalize(&r, &a);
    Copy(o, r);
}

inline Vec4A Neg(const Vec4A &a)
{
    Vec4A r;
    Vfpu_Vec4Scale(&r, &a, -1.0f);
    return r;
}

inline void NegS(Vec4A *o)
{
    *o = Neg(*o);
}

inline void Add4(Vec3WA &o, const Vec3WA &a, const Vec3WA &b)
{
    const Vec3WA *q = &b;
    Vec3Copy r;
    Vfpu_Vec3Add(&r, &a, q);
    Copy(o, r);
}

inline float Dot(const Vec3WA &a, const Vec3WA &b)
{
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

extern "C" int Geom_SphereVsPolygon(
    Vec4A *out, const Vec3WA *c, const Vec3WA *tri, Vec3WA *n, int num, int flag, float rad)
{
    Vec3WA dir, hit, pt, t, cr, e, f, nn;
    Vec3WA *pp = &pt;
    float d = -Dot(*n, tri[0]);
    d = Dot(*n, *c) + d;
    if (fabs((double)d) < rad) {
        Mul(t, *n, -d);
        Add4(pt, *c, t);
        hit = pt;
        int i;
        for (i = 0; i < num; i++) {
            int j = 0;
            if (i != num - 1)
                j = i + 1;
            Sub(e, tri[i], tri[j]);
            Vec3WA *pe = &e;
            Sub(f, tri[i], hit);
            Vec3WA *pf = &f;
            Vfpu_Vec3Cross(&cr, pe, &f);
            dir = cr;
            if (Vfpu_Vec3Dot(n, &dir) < 0.0f)
                break;
        }
        if (i == num) {
            out->x = hit.x;
            out->y = hit.y;
            out->z = hit.z;
            if (d < 0.0f) {
                out->w = d + rad;
                NegS(out);
            } else
                out->w = rad - d;
            return 1;
        }
        if (flag != 1) {
            for (i = 0; i < num; i++) {
                int j = 0;
                if (i != num - 1)
                    j = i + 1;
                if (Geom_SphereVsSegment(out, &tri[i], &tri[j], c, 0.0f, rad)) {
                    n->x = c->x - out->x;
                    n->y = c->y - out->y;
                    n->z = c->z - out->z;
                    Vec3WA *pn = &nn;
                    Nrm(nn, *n);
                    *n = nn;
                    return 2;
                }
            }
        }
    }
    return 0;
}
