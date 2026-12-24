#include "game/vec.h"
#include "game/collision.h"
#include "game/collision_data_funcs.h"
#include "game/collision_funcs.h"

void *Collision_SphereCast(Collision *s, Vec3WA *a, int m, int zz, Vec4A *out, Vec3WA *on, int id, float rad)
{
    Vec3WA k1;
    Vec4A q;
    void *s2 = 0;
    void *res = 0;
    Vec4A i1;
    i1.w = -999999.9f;
    Collision *shape = s;
    if (!shape || !(shape->flags & 2))
        return 0;
    if (shape->flags & 1) {
        res = CollisionData_SphereCast((CollisionMesh *)shape->data, a, m, (int)shape->useGrid, &q, &k1, (int *)id, (Mat4 *)((int *)&shape->matrix), rad);
        if (res) {
            if (!(i1.w <= q.w))
                return 0;
            s2 = res;
            if (on)
                *on = k1;
            i1 = q;
        }
    } else {
        res = CollisionData_SphereCast((CollisionMesh *)shape->data, a, m, (int)shape->useGrid, &q, &k1, (int *)id, 0, rad);
        if (res) {
            if (!(i1.w <= q.w))
                return 0;
            s2 = res;
            if (on)
                *on = k1;
            i1 = q;
        }
    }
    if (s2 && out)
        *out = i1;
    return s2;
}
