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

void *CollisionGroup_Add(int a, char *list, int c, void *mat)
{
    T *t = new T;
    if (t) {
        DList_Init(&t->node);
        t->data = a;
        t->useGrid = c;
        t->flags = 2;
        if (mat) {
            memcpy(t->matrix, mat, 0x40);
            t->flags |= 1;
        } else
            Vfpu_Mat4Identity(t->matrix);
        t->node.data = t;
        DList_InsertBefore((DListNode *)(list + 0x50), &t->node);
    }
    return t;
}

int CollisionGroup_RayCast(CollisionGroup *collisionGroup, Vec3WA *a, Vec3WA *b, int m, Vec4A *out, Vec3WA *on, int id)
{
    Vec3WA n;
    Vec4A hit;
    Vec4A best;
    int ret = 0;
    best.w = -999999.9f;
    for (DListNode *it = collisionGroup->list.next; it != &collisionGroup->list; it = it->next) {
        Collision *collision = (Collision *)it->data;
        if (collision->flags & 2) {
            if (collision->flags & 1) {
                int r = (int)CollisionData_RayCast((CollisionMesh *)collision->data, a, b, m, (int)collision->useGrid,
                    &hit, &n, (int *)id, &collision->matrix);
                if (r && best.w <= hit.w) {
                    ret = r;
                    if (on)
                        *on = n;
                    best = hit;
                }
            } else {
                int r = (int)CollisionData_RayCast(
                    (CollisionMesh *)collision->data, a, b, m, (int)collision->useGrid, &hit, &n, (int *)id, 0);
                if (r && best.w <= hit.w) {
                    ret = r;
                    if (on)
                        *on = n;
                    best = hit;
                }
            }
        }
    }
    if (ret && out)
        *out = best;
    return ret;
}

int CollisionGroup_SphereCast(
    CollisionGroup *collisionGroup, Vec3WA *a, float rad, int m, int, Vec4A *out, Vec3WA *on, Vec3WA *id)
{
    Vec3WA n;
    Vec4A hit;
    Vec4A best;
    int ret = 0;
    best.w = -999999.9f;
    for (DListNode *it = collisionGroup->list.next; it != &collisionGroup->list; it = it->next) {
        Collision *collision = (Collision *)it->data;
        if (collision->flags & 2) {
            if (collision->flags & 1) {
                int r = (int)CollisionData_SphereCast((CollisionMesh *)collision->data, a, m, (int)collision->useGrid,
                    &hit, &n, (int *)id, &collision->matrix, rad);
                if (r && best.w <= hit.w) {
                    ret = r;
                    if (on)
                        *on = n;
                    best = hit;
                }
            } else {
                int r = (int)CollisionData_SphereCast(
                    (CollisionMesh *)collision->data, a, m, (int)collision->useGrid, &hit, &n, (int *)id, 0, rad);
                if (r && best.w <= hit.w) {
                    ret = r;
                    if (on)
                        *on = n;
                    best = hit;
                }
            }
        }
    }
    if (ret && out)
        *out = best;
    return ret;
}
