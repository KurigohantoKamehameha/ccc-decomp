#include "game/addr.h"
#include "game/collision.h"
#include "game/collision_data_funcs.h"
#include "game/collision_funcs.h"
#include "game/d_list_funcs.h"
#include "game/mem_funcs.h"
#include "game/part_collision.h"
#include "game/part_collision_funcs.h"
#include "game/vec.h"

void Collision_SetEnabled(Collision *collision, unsigned char on)
{
    if (collision) {
        if (on)
            collision->flags |= COLLISION_ENABLED;
        else
            collision->flags &= ~COLLISION_ENABLED;
    }
}

void Collision_Delete(Collision *collision)
{
    DList_Remove(&collision->node);
    Mem_Free(collision);
}

void *Collision_RayCast(Collision *collision, Vec3WA *a, Vec3WA *b, int mask, Vec4A *out, Vec3WA *outNormal, Addr attr)
{
    Vec3WA normal;
    Vec4A hit;
    Vec4A best;
    void *result = 0;
    void *hitTri = 0;
    best.w = -999999.9f;
    Collision *shape = collision;
    if (!(shape->flags & COLLISION_ENABLED))
        return 0;
    if (shape->flags & COLLISION_HAS_MATRIX) {
        hitTri = CollisionData_RayCast((CollisionMesh *)shape->data, a, b, mask, (Addr)shape->useGrid, &hit, &normal,
            (int *)attr, (Mat4 *)((int *)&shape->matrix));
        if (hitTri) {
            if (!(best.w <= hit.w))
                return 0;
            result = hitTri;
            if (outNormal)
                *outNormal = normal;
            best = hit;
        }
    } else {
        hitTri = CollisionData_RayCast(
            (CollisionMesh *)shape->data, a, b, mask, (Addr)shape->useGrid, &hit, &normal, (int *)attr, 0);
        if (hitTri) {
            if (!(best.w <= hit.w))
                return 0;
            result = hitTri;
            if (outNormal)
                *outNormal = normal;
            best = hit;
        }
    }
    if (result && out)
        *out = best;
    return result;
}

void *Collision_SphereCast(
    Collision *collision, Vec3WA *a, int mask, int unused, Vec4A *out, Vec3WA *outNormal, Addr count, float radius)
{
    Vec3WA normal;
    Vec4A hit;
    void *result = 0;
    void *hitTri = 0;
    Vec4A best;
    best.w = -999999.9f;
    Collision *shape = collision;
    if (!shape || !(shape->flags & COLLISION_ENABLED))
        return 0;
    if (shape->flags & COLLISION_HAS_MATRIX) {
        hitTri = CollisionData_SphereCast((CollisionMesh *)shape->data, a, mask, (Addr)shape->useGrid, &hit, &normal,
            (int *)count, (Mat4 *)((int *)&shape->matrix), radius);
        if (hitTri) {
            if (!(best.w <= hit.w))
                return 0;
            result = hitTri;
            if (outNormal)
                *outNormal = normal;
            best = hit;
        }
    } else {
        hitTri = CollisionData_SphereCast(
            (CollisionMesh *)shape->data, a, mask, (Addr)shape->useGrid, &hit, &normal, (int *)count, 0, radius);
        if (hitTri) {
            if (!(best.w <= hit.w))
                return 0;
            result = hitTri;
            if (outNormal)
                *outNormal = normal;
            best = hit;
        }
    }
    if (result && out)
        *out = best;
    return result;
}

PartCollision *PartCollision_Ctor(PartCollision *partCollision)
{
    partCollision->owner = 0;
    partCollision->data = 0;
    partCollision->collision = 0;
    return partCollision;
}
