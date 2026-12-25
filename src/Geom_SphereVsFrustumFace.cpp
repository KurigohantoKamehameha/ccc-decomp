#include "game/vec_copy.h"
#include "game/vec.h"
#include "game/geom_funcs.h"
#include "game/libc_funcs.h"
#include "game/vfpu_funcs.h"
#include "game/vec_ops.h"

using namespace vec_ops;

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
