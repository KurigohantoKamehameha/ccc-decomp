#include "game/geom_funcs.h"
#include "game/libc_funcs.h"
#include "game/vec.h"
#include "game/vec_copy.h"
#include "game/vec_ops.h"
#include "game/vfpu_funcs.h"

using namespace vec_ops;

int Geom_SegmentVsPolygon(Vec3Copy *out, const Vec3WA *a, const Vec3WA *b, const Vec3WA *tri, const Vec3WA *n, int cnt)
{
    Vec3WA ac, pt, ab, dir, hit, c, e, f;
    Vec3WA *pp = &pt;
    Sub(ab, *b, *a);
    float d = Vfpu_Vec3Dot(n, &ab);
    if (d == 0.0f)
        return 0;
    Sub(ac, tri[0], *a);
    Scale(pt, ab, Vfpu_Vec3Dot(n, &ac) / d);
    dir = pt;
    if (Vfpu_Vec3Dot(&ab, &dir) < 0.0f)
        return 0;
    float l = Length(dir);
    if (Length(ab) < l)
        return 0;
    Add(pt, *a, dir);
    hit = pt;
    for (int i = 0; i < cnt; i++) {
        int j = 0;
        if (i != cnt - 1)
            j = i + 1;
        Sub(e, tri[i], tri[j]);
        Vec3WA *pe = &e;
        Sub(f, tri[i], hit);
        Vec3WA *pf = &f;
        Vfpu_Vec3Cross(&c, pe, &f);
        dir = c;
        if (Vfpu_Vec3Dot(n, &dir) < -0.0001f)
            return 0;
    }
    out->x = hit.x;
    out->y = hit.y;
    out->z = hit.z;
    out->w = l;
    return 1;
}

static inline float Clamp(const float *v, const float *lo, const float *hi)
{
    float r;
    r = *v < *lo ? *lo : (*hi < *v ? *hi : *v);
    return r;
}

static inline void SphereVsSegmentSub(Vec3WA *o, const Vec3WA *a, const Vec3WA *b, Vec3WA *s)
{
    Vec3WA w;
    Vec3WA *pw = &w;
    Vfpu_Vec3Sub(&w, a, b);
    s->x = w.x;
    s->y = w.y;
    s->z = w.z;
    *o = *s;
}

static inline void SphereVsSegmentAdd(Vec3WA *o, const Vec3WA *a, const Vec3WA *b, Vec3WA *s)
{
    Vec3WA w;
    Vec3WA *pw = &w;
    Vfpu_Vec3Add(&w, a, b);
    s->x = w.x;
    s->y = w.y;
    s->z = w.z;
    *o = *s;
}

static inline void SphereVsSegmentScale(Vec3WA *o, const Vec3WA *a, float k)
{
    Vec3WA w;
    Vfpu_Vec3Scale(&w, a, k);
    o->x = w.x;
    o->y = w.y;
    o->z = w.z;
}

int Geom_SphereVsSegment(Vec4 *out, const Vec3WA *a, const Vec3WA *b, const Vec3WA *p, float r0, float r1)
{
    Vec3WA s;
    float m, lo, hi;
    Vec3WA u;
    Vec3WA d;
    Vec3WA q;
    Vec3WA g;
    Vec3WA *ps = &s, *pg = &g;
    float k, l, r;
    SphereVsSegmentSub(&d, p, a, &s);
    SphereVsSegmentSub(&q, b, a, &s);
    k = Vfpu_Vec3Dot(&d, &q);
    l = Vfpu_Vec3Dot(&q, &q);
    if (l == 0.0f)
        return 0;
    m = k / l;
    lo = 0.0f;
    hi = 1.0f;
    r = r0 + r1;
    k = Clamp(&m, &lo, &hi);
    SphereVsSegmentScale(&u, &q, k);
    {
        const Vec3WA *pu = &u;
        SphereVsSegmentAdd(&d, a, pu, &s);
    }
    SphereVsSegmentSub(&q, &d, p, &s);
    l = Vfpu_Sqrtf(q.x * q.x + q.y * q.y + q.z * q.z);
    if (l <= r) {
        out->x = d.x;
        out->y = d.y;
        out->z = d.z;
        out->w = r - l;
        return 1;
    }
    return 0;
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

int Geom_SphereVsPolygon(Vec4A *out, const Vec3WA *c, const Vec3WA *tri, Vec3WA *n, int num, int flag, float rad)
{
    Vec3WA dir, hit, pt, t, cr, e, f, nn;
    Vec3WA *pp = &pt;
    float d = -Dot(*n, tri[0]);
    d = Dot(*n, *c) + d;
    if (fabs((double)d) < rad) {
        Scale(t, *n, -d);
        Add(pt, *c, t);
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
                if (Geom_SphereVsSegment((Vec4 *)out, &tri[i], &tri[j], c, 0.0f, rad)) {
                    n->x = c->x - out->x;
                    n->y = c->y - out->y;
                    n->z = c->z - out->z;
                    Vec3WA *pn = &nn;
                    Normalize(nn, *n);
                    *n = nn;
                    return 2;
                }
            }
        }
    }
    return 0;
}

int Geom_SphereVsFrustumFace(Vec3Copy *out, const Vec3WA *a, const Vec3WA *tri, Vec3WA *n, float radius, int num)
{
    Vec3WA dir, hit, pt, st, c, e, f, q;
    float d = -(n->x * tri->x + n->y * tri->y + n->z * tri->z);
    d = n->x * a->x + n->y * a->y + n->z * a->z + d;
    if (!(fabs(d) < radius))
        return 0;
    int i;
    Scale(st, *n, -d);
    Vec3WA *ps = &st;
    Add(pt, *a, st);
    hit = pt;
    for (i = 0; i < num; i++) {
        int j = 0;
        if (i != num - 1)
            j = i + 1;
        Sub(e, tri[i], tri[j]);
        Vec3WA *pe = &e;
        Sub(f, tri[i], hit);
        Vec3WA *pf = &f;
        Vfpu_Vec3Cross(&c, pe, &f);
        dir = c;
        if (Vfpu_Vec3Dot(n, &dir) < 0.0f)
            break;
    }
    if (i == num) {
        out->x = hit.x;
        out->y = hit.y;
        out->z = hit.z;
        out->w = radius - d;
        return 1;
    }
    for (i = 0; i < num; i++) {
        int j = 0;
        if (i != num - 1)
            j = i + 1;
        if (Geom_SphereVsSegment((Vec4 *)out, &tri[i], &tri[j], a, 0.0f, radius)) {
            n->x = a->x - out->x;
            n->y = a->y - out->y;
            n->z = a->z - out->z;
            Vec3WA *pq = &q;
            Normalize(q, *n);
            *n = q;
            return 2;
        }
    }
    return 0;
}
