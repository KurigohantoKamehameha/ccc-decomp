#include "game/dlist.h"
#include "game/vec.h"
#include "game/actor.h"
#include "game/field_obj.h"
#include "game/field_obj_list.h"
extern "C" void Vfpu_Vec3Scale(Vec3A *, const Vec3A *, float);

inline void Copy(Vec3A &o, const Vec3A &r)
{
    o.x = r.x;
    o.y = r.y;
    o.z = r.z;
}

struct Mat {
    Vec4A r[4];
};

extern "C" {
void Vfpu_Mat4Identity(Mat *);
void sceVfpuMatrix4RotY(Mat *, Mat *, float);
void Vfpu_Mat4Translate(Mat *, Mat *, Vec4A *);
void *memcpy(void *, const void *, unsigned);
float sceVfpuScalarAtan2(float, float);
}

struct List {
    DListNode head;

    DListNode *Begin() { return head.next; }

    DListNode *End() { return &head; }
};

extern "C" {
extern FieldObjList *g_FieldObjLists[4];
int Field_HasFlag(int);
int CollisionData_RayCast(void *, Vec3A *, Vec3A *, int, int, Vec4A *, Vec3A *, int *, int);
int Collision_RayCast(void *, Vec3A *, Vec3A *, int, Vec4A *, Vec3A *, int);
int Collision_SphereCast(void *, Vec3A *, int, int, Vec4A *, Vec3A *, int *, float);
}

inline void Set(Vec3A &v, float x, float y, float z)
{
    v.x = x;
    v.y = y;
    v.z = z;
}

inline void operator*=(Vec3A &a, float k)
{
    Vec3A n;
    Vec3A *p = &n;
    Vec3A r;
    Vfpu_Vec3Scale(&r, &a, k);
    Copy(n, r);
    a = n;
}

extern "C" void FieldObj_CollideActor(Actor *a)
{
    if (Field_HasFlag(0x10000000))
        return;
    if ((*(int *)&a->flags) & 0x100)
        return;
    for (int k = 0; k < 4; k++) {
        for (DListNode *nd = (*(List *)&g_FieldObjLists[k]->head).Begin();
            nd != (*(List *)&g_FieldObjLists[k]->head).End(); nd = nd->next) {
            FieldObj *o = (FieldObj *)nd->data;
            if (!o)
                continue;
            if ((*(int *)&o->flags) & 0x10008)
                continue;
            if (!(*(void **)&o->collisionData))
                continue;
            if (!o->collision)
                continue;
            Vec3A from, to, n;
            Vec4A hit;
            int count;
            float yaw = sceVfpuScalarAtan2(a->forward.x, a->forward.z);
            from.x = a->pos.x;
            from.y = a->pos.y + 100.0f;
            from.z = a->pos.z;
            Set(to, a->pos.x, a->pos.y - 100.0f, a->pos.z);
            a->stateFlags &= ~0x100;
            int moved = 0;
            if ((a->options & 0x40) || (a->stateFlags & 0x1000000)) {
                from.x = a->pos.x;
                from.y = a->prevPosition.y;
                from.z = a->pos.z;
                to = (*(Vec3A *)&a->prevPosition);
                from.y += 0.5f;
                to.y += 0.5f;
                if (Collision_RayCast(o->collision, &from, &to, 2, &hit, &n, 0)) {
                    a->pos.x = hit.x + n.x * a->settings->width;
                    a->pos.z = hit.z + n.z * a->settings->width;
                    from.x = a->pos.x;
                    from.y = a->pos.y + 100.0f;
                    from.z = a->pos.z;
                    Set(to, a->pos.x, a->pos.y - 100.0f, a->pos.z);
                    a->onGround = CollisionData_RayCast(
                        (*(void **)&o->collisionData), &from, &to, 1, 1, &hit, &a->groundNormal, &a->groundAttr, 0);
                    if (a->onGround)
                        a->pos.y = hit.y;
                }
            }
            from.x = a->pos.x;
            from.y = a->pos.y + 0.6f;
            from.z = a->pos.z;
            for (int i = 0; i < 2; i++) {
                count = 0;
                hit.w = -99999.9f;
                if (Collision_SphereCast(o->collision, &from, 2, 1, &hit, &n, &count, a->settings->width)) {
                    n *= hit.w;
                    from.x += n.x;
                    from.z += n.z;
                    moved = 1;
                    a->stateFlags |= 0x100;
                }
                if (count < 2)
                    break;
            }
            if (moved) {
                Vec4A q;
                q.x = from.x;
                q.y = a->pos.y;
                q.z = from.z;
                q.w = 1.0f;
                Mat m;
                Vfpu_Mat4Identity(&m);
                sceVfpuMatrix4RotY(&m, &m, yaw);
                Vfpu_Mat4Translate(&m, &m, &q);
                memcpy(((Mat *)&a->right), &m, 0x40);
                a->position.x = a->pos.x;
                a->position.y = a->pos.y;
                a->position.z = a->pos.z;
            }
        }
    }
}
