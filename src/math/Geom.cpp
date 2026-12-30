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

inline void FromPointsSub(Vec3Copy &out, const Vec3Copy &a, const Vec3Copy &b)
{
    using namespace vec_ops_copy;
    Vec3Copy diff;
    Vfpu_Vec3Sub(&diff, &a, &b);
    out = diff;
}

Plane *Plane_FromPoints(Plane *plane, const Vec3Copy *from, const Vec3Copy *to, const Vec3Copy *center)
{
    using namespace vec_ops_copy;
    Vec3W normal;
    Vec3Copy edge1, edge2;
    Vec3W unit;
    FromPointsSub(edge1, *from, *to);
    FromPointsSub(edge2, *from, *center);
    Vfpu_Vec3Cross(&normal, &edge1, &edge2);
    unit = normal;
    Normalize(normal, unit);
    unit = normal;
    float distance = unit.x * from->x + unit.y * from->y + unit.z * from->z;
    plane->x = unit.x;
    plane->y = unit.y;
    plane->z = unit.z;
    plane->d = -distance;
    return plane;
}

int Geom_SegmentVsPolygon(
    Vec3Copy *out, const Vec3WA *from, const Vec3WA *to, const Vec3WA *tri, const Vec3WA *normal, int count)
{
    using namespace vec_ops;
    Vec3WA toCorner, tmp, segment, dir, hit, cross, edge, toHit;
    Vec3WA *tmpPtr = &tmp;
    Sub(segment, *to, *from);
    float slope = Vfpu_Vec3Dot(normal, &segment);
    if (slope == 0.0f)
        return 0;
    Sub(toCorner, tri[0], *from);
    Scale(tmp, segment, Vfpu_Vec3Dot(normal, &toCorner) / slope);
    dir = tmp;
    if (Vfpu_Vec3Dot(&segment, &dir) < 0.0f)
        return 0;
    float distance = Length(dir);
    if (Length(segment) < distance)
        return 0;
    Add(tmp, *from, dir);
    hit = tmp;
    for (int i = 0; i < count; i++) {
        int next = 0;
        if (i != count - 1)
            next = i + 1;
        Sub(edge, tri[i], tri[next]);
        Vec3WA *edgePtr = &edge;
        Sub(toHit, tri[i], hit);
        Vec3WA *toHitPtr = &toHit;
        Vfpu_Vec3Cross(&cross, edgePtr, &toHit);
        dir = cross;
        if (Vfpu_Vec3Dot(normal, &dir) < -0.0001f)
            return 0;
    }
    out->x = hit.x;
    out->y = hit.y;
    out->z = hit.z;
    out->w = distance;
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
    Vec3WA diff;
    Vec3WA *diffPtr = &diff;
    Vfpu_Vec3Sub(&diff, from, to);
    delta->x = diff.x;
    delta->y = diff.y;
    delta->z = diff.z;
    *out = *delta;
}

static inline void SphereVsSegmentAdd(Vec3WA *out, const Vec3WA *from, const Vec3WA *to, Vec3WA *delta)
{
    using namespace vec_ops;
    Vec3WA sum;
    Vec3WA *sumPtr = &sum;
    Vfpu_Vec3Add(&sum, from, to);
    delta->x = sum.x;
    delta->y = sum.y;
    delta->z = sum.z;
    *out = *delta;
}

static inline void SphereVsSegmentScale(Vec3WA *out, const Vec3WA *source, float factor)
{
    using namespace vec_ops;
    Vec3WA scaled;
    Vfpu_Vec3Scale(&scaled, source, factor);
    out->x = scaled.x;
    out->y = scaled.y;
    out->z = scaled.z;
}

int Geom_SphereVsSegment(
    Vec4 *out, const Vec3WA *from, const Vec3WA *to, const Vec3WA *position, float radius0, float radius1)
{
    using namespace vec_ops;
    Vec3WA scratch;
    float rate, low, high;
    Vec3WA along;
    Vec3WA toCenter;
    Vec3WA segment;
    Vec3WA unused;
    Vec3WA *scratchPtr = &scratch, *unusedPtr = &unused;
    float amount, length, reach;
    SphereVsSegmentSub(&toCenter, position, from, &scratch);
    SphereVsSegmentSub(&segment, to, from, &scratch);
    amount = Vfpu_Vec3Dot(&toCenter, &segment);
    length = Vfpu_Vec3Dot(&segment, &segment);
    if (length == 0.0f)
        return 0;
    rate = amount / length;
    low = 0.0f;
    high = 1.0f;
    reach = radius0 + radius1;
    amount = Clamp(&rate, &low, &high);
    SphereVsSegmentScale(&along, &segment, amount);
    {
        const Vec3WA *pu = &along;
        SphereVsSegmentAdd(&toCenter, from, pu, &scratch);
    }
    SphereVsSegmentSub(&segment, &toCenter, position, &scratch);
    length = Vfpu_Sqrtf(segment.x * segment.x + segment.y * segment.y + segment.z * segment.z);
    if (length <= reach) {
        out->x = toCenter.x;
        out->y = toCenter.y;
        out->z = toCenter.z;
        out->w = reach - length;
        return 1;
    }
    return 0;
}

inline Vec4A Neg(const Vec4A &vec)
{
    Vec4A negated;
    Vfpu_Vec4Scale(&negated, &vec, -1.0f);
    return negated;
}

inline void Negate(Vec4A *out)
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
                Negate(out);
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

static inline void ClosestPointSub(Vec3WA *out, const Vec3WA *a, const Vec3WA *b, Vec3WA *scratch)
{
    Vec3WA diff;
    Vec3WA *diffPtr = &diff;
    Vfpu_Vec3Sub(&diff, a, b);
    scratch->x = diff.x;
    scratch->y = diff.y;
    scratch->z = diff.z;
    *out = *scratch;
}

static inline void ClosestPointAdd(Vec3WA *out, const Vec3WA *a, const Vec3WA *b, Vec3WA *scratch)
{
    Vec3WA sum;
    Vec3WA *sumPtr = &sum;
    Vfpu_Vec3Add(&sum, a, b);
    scratch->x = sum.x;
    scratch->y = sum.y;
    scratch->z = sum.z;
    *out = *scratch;
}

static inline void ClosestPointScale(Vec3WA *out, const Vec3WA *a, float factor)
{
    Vec3WA scaled;
    Vfpu_Vec3Scale(&scaled, a, factor);
    out->x = scaled.x;
    out->y = scaled.y;
    out->z = scaled.z;
}

int Segment_ClosestPoint(Vec3WA *out, const Vec3WA *from, const Vec3WA *to, const Vec3WA *position)
{
    Vec3WA scratch;
    float rate, low, high;
    Vec3WA along;
    Vec3WA toPoint;
    Vec3WA segment;
    Vec3WA unused;
    Vec3WA *scratchPtr = &scratch, *unusedPtr = &unused;
    float amount, length;
    ClosestPointSub(&toPoint, position, from, &scratch);
    ClosestPointSub(&segment, to, from, &scratch);
    amount = Vfpu_Vec3Dot(&toPoint, &segment);
    length = Vfpu_Vec3Dot(&segment, &segment);
    if (length == 0.0f)
        return 0;
    rate = amount / length;
    low = 0.0f;
    high = 1.0f;
    amount = Clamp(&rate, &low, &high);
    ClosestPointScale(&along, &segment, amount);
    {
        const Vec3WA *alongPtr = &along;
        ClosestPointAdd(&toPoint, from, alongPtr, &scratch);
    }
    ClosestPointSub(&segment, &toPoint, position, &scratch);
    out->x = toPoint.x;
    out->y = toPoint.y;
    out->z = toPoint.z;
    return 1;
}
