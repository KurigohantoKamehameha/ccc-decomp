#include "game/vec.h"

struct Shape { void *f0; int flags; int f8; void *fC; int f10; };
extern "C" void *func_088F6ABC(void *, Vec3WA *, Vec3WA *, int, void *, Vec4A *, Vec3WA *, int, int *);
extern "C" void *func_088F6320(Shape *s, Vec3WA *a, Vec3WA *b, int m, Vec4A *out, Vec3WA *on, int id)
{
    Vec3WA n; Vec4A hit;
    Vec4A best;
    void *ret = 0; void *r = 0;
    best.w = -999999.9f;
    Shape *shape = s;
    if (!(shape->flags & 2)) return 0;
    if (shape->flags & 1) {
        r = func_088F6ABC(shape->f0, a, b, m, shape->fC, &hit, &n, id, &shape->f10);
        if (r) {
            if (!(best.w <= hit.w)) return 0;
            ret = r;
            if (on) *on = n;
            best = hit;
        }
    } else {
        r = func_088F6ABC(shape->f0, a, b, m, shape->fC, &hit, &n, id, 0);
        if (r) {
            if (!(best.w <= hit.w)) return 0;
            ret = r;
            if (on) *on = n;
            best = hit;
        }
    }
    if (ret && out) *out = best;
    return ret;
}
