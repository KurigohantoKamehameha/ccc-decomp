#include "game/vec.h"
#include "game/collision.h"
extern "C" void *CollisionData_RayCast(void *, Vec3WA *, Vec3WA *, int, void *, Vec4A *, Vec3WA *, int, int *);

extern "C" void *Collision_RayCast(Collision *s, Vec3WA *a, Vec3WA *b, int m, Vec4A *out, Vec3WA *on, int id)
{
    Vec3WA n;
    Vec4A hit;
    Vec4A best;
    void *ret = 0;
    void *r = 0;
    best.w = -999999.9f;
    Collision *shape = s;
    if (!(shape->flags & 2))
        return 0;
    if (shape->flags & 1) {
        r = CollisionData_RayCast(shape->data, a, b, m, shape->useGrid, &hit, &n, id, ((int *)&shape->matrix));
        if (r) {
            if (!(best.w <= hit.w))
                return 0;
            ret = r;
            if (on)
                *on = n;
            best = hit;
        }
    } else {
        r = CollisionData_RayCast(shape->data, a, b, m, shape->useGrid, &hit, &n, id, 0);
        if (r) {
            if (!(best.w <= hit.w))
                return 0;
            ret = r;
            if (on)
                *on = n;
            best = hit;
        }
    }
    if (ret && out)
        *out = best;
    return ret;
}
