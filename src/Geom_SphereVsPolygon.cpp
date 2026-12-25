#include "game/vec_copy.h"
#include "game/vec.h"
#include "game/geom_funcs.h"
#include "game/libc_funcs.h"
#include "game/vfpu_funcs.h"
#include "game/vec_ops.h"

using namespace vec_ops;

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
