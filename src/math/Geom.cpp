#include "game/box_funcs.h"
#include "game/geom_funcs.h"
#include "game/libc_funcs.h"
#include "game/plane_funcs.h"
#include "game/segment_funcs.h"
#include "game/shape_funcs.h"
#include "game/sphere_funcs.h"
#include "game/vec.h"
#include "game/vec_copy.h"
#include "game/vec_ops.h"
#include "game/vfpu_funcs.h"

typedef struct Shape {
    char pad00[0x14];
    float angle;
    char pad18[12];
    float radius;
    int pad28;
    unsigned flags;
    Vec3A minimum, maximum;
} Shape;

int Shape_ContainsPoint(const Vec4A *origin, const Shape *shape, const Vec4A *point)
{
    if (shape->flags & 8) {
        if (!Sphere_Overlaps((const Vec3Copy *)point, (const Vec3Copy *)origin, 0.0f, shape->radius))
            return 0;
    } else if (shape->flags & 16) {
        Mat44A transform;
        Vec4A position;
        Vec3A minimum;
        Vfpu_Mat4Identity(&transform);
        sceVfpuMatrix4RotY(&transform, &transform, shape->angle);
        position.x = origin->x;
        position.y = origin->y;
        position.z = origin->z;
        position.w = 1.0f;
        minimum = shape->minimum;
        if (minimum.y == 0.0f)
            minimum.y = -0.1f;
        Vfpu_Mat4Translate(&transform, &transform, &position);
        if (!Box_ContainsPoint((Vec3 *)point, (Vec3 *)&minimum, (Vec3 *)&shape->maximum, (const Mat44A *)&transform))
            return 0;
    }
    return 1;
}

struct Plane {
    float x, y, z, d;
};

inline void FromPointsSub(Vec3Copy &o, const Vec3Copy &a, const Vec3Copy &b)
{
    using namespace vec_ops_copy;
    Vec3Copy r;
    Vfpu_Vec3Sub(&r, &a, &b);
    o = r;
}

Plane *Plane_FromPoints(Plane *plane, const Vec3Copy *from, const Vec3Copy *to, const Vec3Copy *center)
{
    using namespace vec_ops_copy;
    Vec3W n;
    Vec3Copy e1, e2;
    Vec3W q;
    FromPointsSub(e1, *from, *to);
    FromPointsSub(e2, *from, *center);
    Vfpu_Vec3Cross(&n, &e1, &e2);
    q = n;
    Normalize(n, q);
    q = n;
    float d = q.x * from->x + q.y * from->y + q.z * from->z;
    plane->x = q.x;
    plane->y = q.y;
    plane->z = q.z;
    plane->d = -d;
    return plane;
}

int Geom_SegmentVsPolygon(
    Vec3Copy *out, const Vec3WA *from, const Vec3WA *to, const Vec3WA *tri, const Vec3WA *normal, int cnt)
{
    using namespace vec_ops;
    Vec3WA ac, pt, ab, dir, hit, c, e, f;
    Vec3WA *pp = &pt;
    Sub(ab, *to, *from);
    float d = Vfpu_Vec3Dot(normal, &ab);
    if (d == 0.0f)
        return 0;
    Sub(ac, tri[0], *from);
    Scale(pt, ab, Vfpu_Vec3Dot(normal, &ac) / d);
    dir = pt;
    if (Vfpu_Vec3Dot(&ab, &dir) < 0.0f)
        return 0;
    float l = Length(dir);
    if (Length(ab) < l)
        return 0;
    Add(pt, *from, dir);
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
        if (Vfpu_Vec3Dot(normal, &dir) < -0.0001f)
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

static inline void SphereVsSegmentSub(Vec3WA *out, const Vec3WA *from, const Vec3WA *to, Vec3WA *delta)
{
    using namespace vec_ops;
    Vec3WA w;
    Vec3WA *pw = &w;
    Vfpu_Vec3Sub(&w, from, to);
    delta->x = w.x;
    delta->y = w.y;
    delta->z = w.z;
    *out = *delta;
}

static inline void SphereVsSegmentAdd(Vec3WA *out, const Vec3WA *from, const Vec3WA *to, Vec3WA *delta)
{
    using namespace vec_ops;
    Vec3WA w;
    Vec3WA *pw = &w;
    Vfpu_Vec3Add(&w, from, to);
    delta->x = w.x;
    delta->y = w.y;
    delta->z = w.z;
    *out = *delta;
}

static inline void SphereVsSegmentScale(Vec3WA *out, const Vec3WA *source, float k)
{
    using namespace vec_ops;
    Vec3WA w;
    Vfpu_Vec3Scale(&w, source, k);
    out->x = w.x;
    out->y = w.y;
    out->z = w.z;
}

int Geom_SphereVsSegment(Vec4 *out, const Vec3WA *from, const Vec3WA *to, const Vec3WA *position, float r0, float r1)
{
    using namespace vec_ops;
    Vec3WA s;
    float m, lo, hi;
    Vec3WA u;
    Vec3WA d;
    Vec3WA q;
    Vec3WA g;
    Vec3WA *ps = &s, *pg = &g;
    float k, l, r;
    SphereVsSegmentSub(&d, position, from, &s);
    SphereVsSegmentSub(&q, to, from, &s);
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
        SphereVsSegmentAdd(&d, from, pu, &s);
    }
    SphereVsSegmentSub(&q, &d, position, &s);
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

inline void NegS(Vec4A *out)
{
    *out = Neg(*out);
}

int Geom_SphereVsPolygon(
    Vec4A *out, const Vec3WA *center, const Vec3WA *tri, Vec3WA *normal, int num, int flag, float rad)
{
    using namespace vec_ops;
    Vec3WA dir, hit, pt, t, cr, e, f, nn;
    Vec3WA *pp = &pt;
    float d = -Dot(*normal, tri[0]);
    d = Dot(*normal, *center) + d;
    if (fabs((double)d) < rad) {
        Scale(t, *normal, -d);
        Add(pt, *center, t);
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
            if (Vfpu_Vec3Dot(normal, &dir) < 0.0f)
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
                if (Geom_SphereVsSegment((Vec4 *)out, &tri[i], &tri[j], center, 0.0f, rad)) {
                    normal->x = center->x - out->x;
                    normal->y = center->y - out->y;
                    normal->z = center->z - out->z;
                    Vec3WA *pn = &nn;
                    Normalize(nn, *normal);
                    *normal = nn;
                    return 2;
                }
            }
        }
    }
    return 0;
}

int Geom_SphereVsFrustumFace(
    Vec3Copy *out, const Vec3WA *source, const Vec3WA *tri, Vec3WA *normal, float radius, int num)
{
    using namespace vec_ops;
    Vec3WA dir, hit, pt, st, c, e, f, q;
    float d = -(normal->x * tri->x + normal->y * tri->y + normal->z * tri->z);
    d = normal->x * source->x + normal->y * source->y + normal->z * source->z + d;
    if (!(fabs(d) < radius))
        return 0;
    int i;
    Scale(st, *normal, -d);
    Vec3WA *ps = &st;
    Add(pt, *source, st);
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
        if (Vfpu_Vec3Dot(normal, &dir) < 0.0f)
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
        if (Geom_SphereVsSegment((Vec4 *)out, &tri[i], &tri[j], source, 0.0f, radius)) {
            normal->x = source->x - out->x;
            normal->y = source->y - out->y;
            normal->z = source->z - out->z;
            Vec3WA *pq = &q;
            Normalize(q, *normal);
            *normal = q;
            return 2;
        }
    }
    return 0;
}

static inline void ClosestPointSub(Vec3WA *o, const Vec3WA *a, const Vec3WA *b, Vec3WA *s)
{
    Vec3WA w;
    Vec3WA *pw = &w;
    Vfpu_Vec3Sub(&w, a, b);
    s->x = w.x;
    s->y = w.y;
    s->z = w.z;
    *o = *s;
}

static inline void ClosestPointAdd(Vec3WA *o, const Vec3WA *a, const Vec3WA *b, Vec3WA *s)
{
    Vec3WA w;
    Vec3WA *pw = &w;
    Vfpu_Vec3Add(&w, a, b);
    s->x = w.x;
    s->y = w.y;
    s->z = w.z;
    *o = *s;
}

static inline void ClosestPointScale(Vec3WA *o, const Vec3WA *a, float k)
{
    Vec3WA w;
    Vfpu_Vec3Scale(&w, a, k);
    o->x = w.x;
    o->y = w.y;
    o->z = w.z;
}

int Segment_ClosestPoint(Vec3WA *out, const Vec3WA *from, const Vec3WA *to, const Vec3WA *position)
{
    Vec3WA s;
    float m, lo, hi;
    Vec3WA u;
    Vec3WA d;
    Vec3WA q;
    Vec3WA g;
    Vec3WA *ps = &s, *pg = &g;
    float k, l;
    ClosestPointSub(&d, position, from, &s);
    ClosestPointSub(&q, to, from, &s);
    k = Vfpu_Vec3Dot(&d, &q);
    l = Vfpu_Vec3Dot(&q, &q);
    if (l == 0.0f)
        return 0;
    m = k / l;
    lo = 0.0f;
    hi = 1.0f;
    k = Clamp(&m, &lo, &hi);
    ClosestPointScale(&u, &q, k);
    {
        const Vec3WA *pu = &u;
        ClosestPointAdd(&d, from, pu, &s);
    }
    ClosestPointSub(&q, &d, position, &s);
    out->x = d.x;
    out->y = d.y;
    out->z = d.z;
    return 1;
}
