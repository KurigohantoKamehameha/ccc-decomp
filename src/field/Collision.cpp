#include "game/collision.h"
#include "game/collision_data_funcs.h"
#include "game/collision_funcs.h"
#include "game/d_list_funcs.h"
#include "game/mem_funcs.h"
#include "game/vec.h"

void Collision_SetEnabled(Collision *collision, unsigned char on)
{
    if (collision) {
        if (on)
            collision->flags |= 2;
        else
            collision->flags &= ~2;
    }
}

void Collision_Delete(Collision *collision)
{
    DList_Remove(&collision->node);
    Mem_Free(collision);
}

void *Collision_RayCast(Collision *collision, Vec3WA *a, Vec3WA *b, int m, Vec4A *out, Vec3WA *on, int id)
{
    Vec3WA n;
    Vec4A hit;
    Vec4A best;
    void *ret = 0;
    void *r = 0;
    best.w = -999999.9f;
    Collision *shape = collision;
    if (!(shape->flags & 2))
        return 0;
    if (shape->flags & 1) {
        r = CollisionData_RayCast((CollisionMesh *)shape->data, a, b, m, (int)shape->useGrid, &hit, &n, (int *)id,
            (Mat4 *)((int *)&shape->matrix));
        if (r) {
            if (!(best.w <= hit.w))
                return 0;
            ret = r;
            if (on)
                *on = n;
            best = hit;
        }
    } else {
        r = CollisionData_RayCast((CollisionMesh *)shape->data, a, b, m, (int)shape->useGrid, &hit, &n, (int *)id, 0);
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

void *Collision_SphereCast(Collision *collision, Vec3WA *a, int m, int zz, Vec4A *out, Vec3WA *on, int id, float rad)
{
    Vec3WA k1;
    Vec4A q;
    void *s2 = 0;
    void *res = 0;
    Vec4A i1;
    i1.w = -999999.9f;
    Collision *shape = collision;
    if (!shape || !(shape->flags & 2))
        return 0;
    if (shape->flags & 1) {
        res = CollisionData_SphereCast((CollisionMesh *)shape->data, a, m, (int)shape->useGrid, &q, &k1, (int *)id,
            (Mat4 *)((int *)&shape->matrix), rad);
        if (res) {
            if (!(i1.w <= q.w))
                return 0;
            s2 = res;
            if (on)
                *on = k1;
            i1 = q;
        }
    } else {
        res = CollisionData_SphereCast(
            (CollisionMesh *)shape->data, a, m, (int)shape->useGrid, &q, &k1, (int *)id, 0, rad);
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
