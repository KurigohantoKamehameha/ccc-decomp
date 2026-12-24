#include "game/actor_funcs.h"
#include "game/mat4_axes.h"
#include "game/save.h"
#include "game/vec_ops.h"

extern "C" {
void Vfpu_Mat4Identity(Mat4Axes *);
void sceVfpuMatrix4RotX(Mat4Axes *, Mat4Axes *, float);
void sceVfpuMatrix4RotY(Mat4Axes *, Mat4Axes *, float);
void Vfpu_Mat4Translate(Mat4Axes *, Mat4Axes *, Vec4A *);
void Vfpu_Mat4TransformVec4(Vec4A *, Mat4Axes *, Vec4A *);
void *memcpy(void *, const void *, unsigned);
double fabs(double);
float sceVfpuScalarAtan2(float, float);
}

extern "C" {
void *BgField_GetCollision(void);
void *BgField_GetCollisionList(void);
int Field_HasFlag(int);
int Event_Get(void);
int CollisionData_RayCast(void *, Pos3W *, Pos3W *, int, int, Vec4A *, Pos3W *, int *, int);
int CollisionGroup_RayCast(void *, Pos3W *, Pos3W *, int, Vec4A *, Pos3W *, int);
int CollisionGroup_SphereCast(void *, Pos3W *, int, int, Vec4A *, Pos3W *, int *, float);
}

inline void Set(Pos3W &v, float x, float y, float z)
{
    v.x = x;
    v.y = y;
    v.z = z;
}

void Actor_UpdateGround(Actor *actor)
{
    void *mesh = BgField_GetCollision();
    void *group = BgField_GetCollisionList();
    if (Field_HasFlag(0x10000000))
        return;
    if (actor->flags & ACTOR_NO_FIELD_COLLISION)
        return;
    if (!mesh)
        return;
    if (!group)
        return;
    Pos3W from, to, normal;
    Vec4A hit;
    int count;
    float yaw = sceVfpuScalarAtan2(actor->forward.x, actor->forward.z);
    from.x = actor->pos.x;
    from.y = actor->pos.y + 100.0f;
    from.z = actor->pos.z;
    Set(to, actor->pos.x, actor->pos.y - 100.0f, actor->pos.z);
    actor->onGround =
        CollisionData_RayCast(mesh, &from, &to, 1, 1, &hit, (Pos3W *)&actor->groundNormal, &actor->groundAttr, 0);
    if (actor->onGround) {
        if (!Event_Get() && (g_GameState.area != 0x20 || g_GameState.area != 0x21))
            actor->pos.y = hit.y;
    }
    actor->stateFlags &= ~ACTOR_STATE_TOUCHING_WALL;
    int moved = 0;
    if ((actor->options & 0x40) || (actor->stateFlags & ACTOR_STATE_PUSHED)) {
        from.x = actor->pos.x;
        from.y = actor->prevPosition.y;
        from.z = actor->pos.z;
        to = *(Pos3W *)&actor->prevPosition;
        from.y += 0.5f;
        to.y += 0.5f;
        if (CollisionGroup_RayCast(group, &from, &to, 2, &hit, &normal, 0)) {
            actor->pos.x = hit.x + normal.x * actor->settings->width;
            actor->pos.z = hit.z + normal.z * actor->settings->width;
            from.x = actor->pos.x;
            from.y = actor->pos.y + 100.0f;
            from.z = actor->pos.z;
            Set(to, actor->pos.x, actor->pos.y - 100.0f, actor->pos.z);
            actor->onGround = CollisionData_RayCast(
                mesh, &from, &to, 1, 1, &hit, (Pos3W *)&actor->groundNormal, &actor->groundAttr, 0);
            if (actor->onGround)
                actor->pos.y = hit.y;
        }
    }
    from.x = actor->pos.x;
    from.y = actor->pos.y + 0.6f;
    from.z = actor->pos.z;
    for (int i = 0; i < 2; i++) {
        count = 0;
        hit.w = -99999.9f;
        if (CollisionGroup_SphereCast(group, &from, 2, 1, &hit, &normal, &count, actor->settings->width)) {
            normal *= hit.w;
            from.x += normal.x;
            from.z += normal.z;
            moved = 1;
            actor->stateFlags |= ACTOR_STATE_TOUCHING_WALL;
        }
        if (count < 2)
            break;
    }
    if (moved) {
        Vec4A position;
        position.x = from.x;
        position.y = actor->pos.y;
        position.z = from.z;
        position.w = 1.0f;
        Mat4Axes matrix;
        Vfpu_Mat4Identity(&matrix);
        sceVfpuMatrix4RotY(&matrix, &matrix, yaw);
        Vfpu_Mat4Translate(&matrix, &matrix, &position);
        memcpy(&actor->right, &matrix, 0x40);
        actor->position.x = actor->pos.x;
        actor->position.y = actor->pos.y;
        actor->position.z = actor->pos.z;
    }
}
