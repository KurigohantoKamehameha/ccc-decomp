#include "game/vec.h"

struct Shape { void *data; int flags; int f8; void *useGrid; int matrix; };
extern "C" void *CollisionData_RayCast(void *, Vec3WA *, Vec3WA *, int, void *, Vec4A *, Vec3WA *, int, int *);
extern "C" void *Collision_RayCast(Shape *s, Vec3WA *a, Vec3WA *b, int m, Vec4A *out, Vec3WA *on, int id)
{
    Vec3WA n; Vec4A hit;
    Vec4A best;
    void *ret = 0; void *r = 0;
    best.w = -999999.9f;
    Shape *shape = s;
    if (!(shape->flags & 2)) return 0;
    if (shape->flags & 1) {
        r = CollisionData_RayCast(shape->data, a, b, m, shape->useGrid, &hit, &n, id, &shape->matrix);
        if (r) {
            if (!(best.w <= hit.w)) return 0;
            ret = r;
            if (on) *on = n;
            best = hit;
        }
    } else {
        r = CollisionData_RayCast(shape->data, a, b, m, shape->useGrid, &hit, &n, id, 0);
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
