#include "game/dispatch.h"
#include "game/new_size.h"
#include "game/vfpu_funcs.h"
#include "game/actor_funcs.h"
#include "game/chara_id_funcs.h"
#include "game/heap3_funcs.h"
#include "game/look_at_funcs.h"
#include "game/look_pose.h"
#include "game/look_pose_funcs.h"
#include "game/mem_funcs.h"
#include "game/model_funcs.h"
#include "game/motion_set.h"
#include "game/vec.h"

void Actor_InitLookAtNpc(Actor *actor, int charaId)
{
    ActorMotion *motion = &actor->motion;
    actor->model.shapeMotion = motion;
    LookAt_Init(motion, 10.0f, &actor->model, actor, charaId);
    LookAt_SetPendingFlag1(motion);
}

void Actor_ReleaseLookAtNpc(Actor *actor)
{
    LookAt_Release(&actor->motion);
    LookAt_ClearPendingFlag1(&actor->motion);
    actor->model.shapeMotion = 0;
}

void Actor_ReleaseLookAt(Actor *actor)
{
    LookAt_Release(&actor->motion);
    actor->model.shapeMotion = 0;
}

void Actor_SuspendLookAt(Actor *actor)
{
    LookAt_Suspend(&actor->motion);
}

void Actor_ResumeLookAt(Actor *actor)
{
    LookAt_Resume(&actor->motion);
}

void Actor_ResetLookAt(Actor *actor)
{
    LookAt_Reset(&actor->motion);
}

void Actor_SetLookAtMode(Actor *actor, int mode)
{
    LookAt_SetMode(&actor->motion, mode);
}

void Actor_StartLookAtMode(Actor *actor, int mode)
{
    Vec4 head;
    ActorMotion *lookAt = &actor->motion;
    Actor_GetHeadPos(actor, &head);
    LookAt_StartMode(&actor->motion, mode, (const Vec3W *)&head, (const Vec3W *)Actor_GetRotation(actor));
}

void Actor_LookAtActor(Actor *actor, const AnyVec3 *position, int actorId)
{
    LookAt_SetActorTarget(&actor->motion, actorId);
}

void Actor_StartLookAtActor(Actor *actor, const AnyVec3 *target, int mode)
{
    ActorMotion *motion = &actor->motion;
    Vec3WA head;
    Actor_GetHeadPos(actor, &head);
    LookAt_StartActorTarget(&actor->motion, mode, (const Vec3W *)&head, (const Vec3W *)Actor_GetRotation(actor));
}

void Actor_SetLookAtRange(Actor *actor, float range)
{
    LookAt_SetRange(&actor->motion, range);
}

void Actor_LookAtPoint(Actor *actor, float x, float y, float z)
{
    struct Vec4 v;
    v.x = x;
    v.y = y;
    v.z = z;
    LookAt_SetPointTarget(&actor->motion, (const Vec3W *)&v);
}

void Actor_SetLookAtAngles(Actor *actor, int time, int mode, float x, float y, float z)
{
    LookAt_SetAngles(&actor->motion, time, mode, x, y, z);
}

int Actor_IsLookAtDone(Actor *actor)
{
    return LookAt_IsTurnDone(&actor->motion);
}

void Actor_DisableLookAt(Actor *actor)
{
    LookAt_Disable(&actor->motion);
}

void Actor_EnableLookAt(Actor *actor)
{
    LookAt_Enable(&actor->motion);
}

void Actor_EnableLookPitch(Actor *actor)
{
    LookAt_EnablePitch(&actor->motion);
}

void Actor_DisableLookPitch(Actor *actor)
{
    LookAt_DisablePitch(&actor->motion);
}

void Actor_EnableLookYaw(Actor *actor)
{
    LookAt_EnableYaw(&actor->motion);
}

void Actor_DisableLookYaw(Actor *actor)
{
    LookAt_DisableYaw(&actor->motion);
}

void Actor_ClearLookAtHold(Actor *actor)
{
    LookAt_ClearHold(&actor->motion);
}

void Actor_SetLookAtHold(Actor *actor)
{
    LookAt_SetHold(&actor->motion);
}

void Actor_EnableLookBody(Actor *actor)
{
    LookAt_EnableBody(&actor->motion);
}

void Actor_DisableLookBody(Actor *actor)
{
    LookAt_DisableBody(&actor->motion);
}

void Actor_SyncLookAt(Actor *actor)
{
    LookAt_SyncToPose(&actor->motion);
}

struct NewLookPose : LookPose {
    ORIGINAL_CTOR(NewLookPose, (), (void *), (self), LookPose_Ctor);
};

GLOBAL_INLINE void *operator new(NewSize size)
{
    return Mem_New(size);
}

inline void *operator new(NewSize, void *p)
{
    return p;
}

void Actor_CreateLookPose(Actor *actor)
{
    if (CharaId_IsMaster(actor->id) || CharaId_IsNpc(actor->id) || CharaId_IsServantModel(actor->id)) {
        Model *model = &actor->model;
        void *first = Model_GetBoneMatrix(model, Model_FindBone(model, 4));
        void *second = Model_GetBoneMatrix(model, Model_FindBone(model, 2));
        void *third = Model_GetBoneMatrix(model, Model_FindBone(model, 3));
        if (first && second && third) {
            NewLookPose *pose;
            if (actor->async) {
                pose = new (Heap3_NewTagged(400, 1)) NewLookPose;
                actor->lookPose = pose;
            } else {
                pose = new NewLookPose;
                actor->lookPose = pose;
            }
            if (pose)
                LookPose_Set(pose, (Mat4 *)first, (Mat4 *)second, (Mat4 *)third);
        }
    }
}

void Actor_DeleteLookPose(Actor *actor)
{
    if (actor->lookPose == 0) {
        return;
    }
    LookPose_Dtor(actor->lookPose, 3);
    actor->lookPose = 0;
}

inline int IsBlending(const Actor *actor)
{
    if (actor->model.blend != 1.0f)
        return 1;
    return 0;
}

inline Mat4 GetHeadBone(const Actor *actor)
{
    return *&actor->motion.headBone;
}

inline Mat4 GetBodyBone(const Actor *actor)
{
    return *&actor->motion.bodyBone;
}

inline Mat4 GetBone3(const Actor *actor)
{
    return *&actor->motion.bone3;
}

void Actor_UpdateLookPose(Actor *actor, unsigned char force)
{
    int motionId = -1;
    if (actor->model.motion)
        motionId = ((int *)actor->model.motion)[1];
    int update = 0;
    if (force)
        update = 1;
    else {
        if (!IsBlending(actor))
            update = 1;
    }
    if (update) {
        if (actor->id >= 0x9E && actor->id < 0xD0) {
            if (motionId >= 0xA1 && motionId < 0xA4)
                LookAt_UseBoneMatrix(&actor->motion);
            else
                LookAt_UseActorMatrix(&actor->motion);
        } else
            LookAt_UseActorMatrix(&actor->motion);
        if (actor->lookPose) {
            Mat4 head, body, bone3;
            head = GetHeadBone(actor);
            body = GetBodyBone(actor);
            LookPose_Update(actor->lookPose, &head, &body, (&(bone3 = GetBone3(actor))), motionId, force);
        }
    }
}

union M {
    Mat4 words;

    struct {
        int m[12];
        Vec3A pos;
    };
};

extern "C" {
}

void Actor_GetHeadPos(Actor *actor, AnyVec3 *out)
{
    Vec3A *position = (Vec3A *)Actor_BackupPos(actor);
    if (position) {
        *(Vec3A *)out = *position;
    }
    Vec3A headPos;
    M head;
    head.words = Actor_GetHeadMatrix(actor);
    Vec3A *headPosPtr = &headPos;
    float x = head.pos.x, y = head.pos.y, z = head.pos.z;
    headPos.x = x;
    headPos.y = y;
    headPos.z = z;
    *(Vec3A *)out = headPos;
}

void Actor_InitLookAt(Actor *actor)
{
    actor->model.shapeMotion = &actor->motion;
    LookAt_Init(&actor->motion, 3.0f, &actor->model, actor, actor->id);
}
