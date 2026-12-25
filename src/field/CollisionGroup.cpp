#include "game/collision_group.h"
#include "game/collision.h"
#include "game/collision_data_funcs.h"
#include "game/collision_funcs.h"
#include "game/collision_group_funcs.h"
#include "game/d_list_funcs.h"
#include "game/dlist.h"
#include "game/libc_funcs.h"
#include "game/mem_funcs.h"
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

inline void *operator new(unsigned int size)
{
    return Mem_New(size);
}

struct T {
    int data;
    unsigned int flags;
    int f8;
    int useGrid;
    float matrix[16];
    DListNode node;
    char pad[0x60 - 0x5C];

    T() {}
};

void *CollisionGroup_Add(int data, char *list, int useGrid, void *matrix)
{
    T *collision = new T;
    if (collision) {
        DList_Init(&collision->node);
        collision->data = data;
        collision->useGrid = useGrid;
        collision->flags = 2;
        if (matrix) {
            memcpy(collision->matrix, matrix, 0x40);
            collision->flags |= 1;
        } else
            Vfpu_Mat4Identity(collision->matrix);
        collision->node.data = collision;
        DList_InsertBefore((DListNode *)(list + 0x50), &collision->node);
    }
    return collision;
}

int CollisionGroup_RayCast(
    CollisionGroup *collisionGroup, Vec3WA *a, Vec3WA *b, int mask, Vec4A *out, Vec3WA *outNormal, int attr)
{
    Vec3WA normal;
    Vec4A hit;
    Vec4A best;
    int result = 0;
    best.w = -999999.9f;
    for (DListNode *it = collisionGroup->list.next; it != &collisionGroup->list; it = it->next) {
        Collision *collision = (Collision *)it->data;
        if (collision->flags & 2) {
            if (collision->flags & 1) {
                int hitTri = (int)CollisionData_RayCast((CollisionMesh *)collision->data, a, b, mask,
                    (int)collision->useGrid, &hit, &normal, (int *)attr, &collision->matrix);
                if (hitTri && best.w <= hit.w) {
                    result = hitTri;
                    if (outNormal)
                        *outNormal = normal;
                    best = hit;
                }
            } else {
                int hitTri = (int)CollisionData_RayCast((CollisionMesh *)collision->data, a, b, mask,
                    (int)collision->useGrid, &hit, &normal, (int *)attr, 0);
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

int CollisionGroup_SphereCast(CollisionGroup *collisionGroup, Vec3WA *a, float radius, int mask, int, Vec4A *out,
    Vec3WA *outNormal, Vec3WA *count)
{
    Vec3WA normal;
    Vec4A hit;
    Vec4A best;
    int result = 0;
    best.w = -999999.9f;
    for (DListNode *it = collisionGroup->list.next; it != &collisionGroup->list; it = it->next) {
        Collision *collision = (Collision *)it->data;
        if (collision->flags & 2) {
            if (collision->flags & 1) {
                int hitTri = (int)CollisionData_SphereCast((CollisionMesh *)collision->data, a, mask,
                    (int)collision->useGrid, &hit, &normal, (int *)count, &collision->matrix, radius);
                if (hitTri && best.w <= hit.w) {
                    result = hitTri;
                    if (outNormal)
                        *outNormal = normal;
                    best = hit;
                }
            } else {
                int hitTri = (int)CollisionData_SphereCast((CollisionMesh *)collision->data, a, mask,
                    (int)collision->useGrid, &hit, &normal, (int *)count, 0, radius);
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
