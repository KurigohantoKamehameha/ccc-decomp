#include "game/addr.h"
#include "game/collision_group.h"
#include "game/collision.h"
#include "game/collision_data_funcs.h"
#include "game/collision_funcs.h"
#include "game/collision_group_funcs.h"
#include "game/d_list_funcs.h"
#include "game/dlist.h"
#include "game/libc_funcs.h"
#include "game/mem_funcs.h"
#include "game/new_size.h"
#include "game/vec.h"
#include "game/vfpu_funcs.h"

void CollisionGroup_Init(CollisionGroup *group)
{
    DList_Init(&group->list);
}

void CollisionGroup_Clear(CollisionGroup *group)
{
    DListNode *node = group->list.next;
    while (node != &group->list) {
        Collision *collision = (Collision *)node->data;
        node = node->next;
        Collision_Delete(collision);
    }
}

GLOBAL_INLINE void *operator new(NewSize size)
{
    return Mem_New(size);
}

struct CollisionInit : Collision {
    CollisionInit() {}
};

void *CollisionGroup_Add(Addr data, char *list, Addr useGrid, void *matrix)
{
    Collision *collision = new CollisionInit;
    if (collision) {
        DList_Init(&collision->node);
        collision->data = (void *)data;
        collision->useGrid = (void *)useGrid;
        collision->flags = COLLISION_ENABLED;
        if (matrix) {
            memcpy(&collision->matrix, matrix, 0x40);
            collision->flags |= COLLISION_HAS_MATRIX;
        } else
            Vfpu_Mat4Identity(&collision->matrix);
        collision->node.data = collision;
        DList_InsertBefore((DListNode *)(list + 0x50), &collision->node);
    }
    return collision;
}

Addr CollisionGroup_RayCast(
    CollisionGroup *collisionGroup, Vec3WA *a, Vec3WA *b, int mask, Vec4A *out, Vec3WA *outNormal, Addr attr)
{
    Vec3WA normal;
    Vec4A hit;
    Vec4A best;
    Addr result = 0;
    best.w = -999999.9f;
    for (DListNode *it = collisionGroup->list.next; it != &collisionGroup->list; it = it->next) {
        Collision *collision = (Collision *)it->data;
        if (collision->flags & COLLISION_ENABLED) {
            if (collision->flags & COLLISION_HAS_MATRIX) {
                Addr hitTri = (Addr)CollisionData_RayCast((CollisionMesh *)collision->data, a, b, mask,
                    (Addr)collision->useGrid, &hit, &normal, (int *)attr, &collision->matrix);
                if (hitTri && best.w <= hit.w) {
                    result = hitTri;
                    if (outNormal)
                        *outNormal = normal;
                    best = hit;
                }
            } else {
                Addr hitTri = (Addr)CollisionData_RayCast((CollisionMesh *)collision->data, a, b, mask,
                    (Addr)collision->useGrid, &hit, &normal, (int *)attr, 0);
                if (hitTri && best.w <= hit.w) {
                    result = hitTri;
                    if (outNormal)
                        *outNormal = normal;
                    best = hit;
                }
            }
        }
    }
    if (result && out)
        *out = best;
    return result;
}

Addr CollisionGroup_SphereCast(CollisionGroup *collisionGroup, Vec3WA *a, float radius, int mask, int, Vec4A *out,
    Vec3WA *outNormal, Vec3WA *count)
{
    Vec3WA normal;
    Vec4A hit;
    Vec4A best;
    Addr result = 0;
    best.w = -999999.9f;
    for (DListNode *it = collisionGroup->list.next; it != &collisionGroup->list; it = it->next) {
        Collision *collision = (Collision *)it->data;
        if (collision->flags & COLLISION_ENABLED) {
            if (collision->flags & COLLISION_HAS_MATRIX) {
                Addr hitTri = (Addr)CollisionData_SphereCast((CollisionMesh *)collision->data, a, mask,
                    (Addr)collision->useGrid, &hit, &normal, (int *)count, &collision->matrix, radius);
                if (hitTri && best.w <= hit.w) {
                    result = hitTri;
                    if (outNormal)
                        *outNormal = normal;
                    best = hit;
                }
            } else {
                Addr hitTri = (Addr)CollisionData_SphereCast((CollisionMesh *)collision->data, a, mask,
                    (Addr)collision->useGrid, &hit, &normal, (int *)count, 0, radius);
                if (hitTri && best.w <= hit.w) {
                    result = hitTri;
                    if (outNormal)
                        *outNormal = normal;
                    best = hit;
                }
            }
        }
    }
    if (result && out)
        *out = best;
    return result;
}
