#include "game/unsized.h"
#include "game/force_inline.h"
#include "game/actor.h"
#include "game/actor_funcs.h"
#include "game/actor_motion.h"
#include "game/angle.h"
#include "game/angle_funcs.h"
#include "game/area_shape.h"
#include "game/area_shape_funcs.h"
#include "game/battle_skills.h"
#include "game/chara_ids.h"
#include "game/field_funcs.h"
#include "game/field_trigger_funcs.h"
#include "game/game_flags.h"
#include "game/libc_funcs.h"
#include "game/look_at_funcs.h"
#include "game/look_at_globals.h"
#include "game/look_turn_funcs.h"
#include "game/mat4_funcs.h"
#include "game/mem_funcs.h"
#include "game/model_funcs.h"
#include "game/motion_keys_funcs.h"
#include "game/save.h"
#include "game/vec.h"
#include "game/vec_ops.h"
#include "game/vfpu_funcs.h"

using namespace vec_ops;

extern "C" {
void *LookParams_Ctor(void *);
extern char D_08A2D478[UNSIZED];
double func_089952BC(double);
extern const int g_HeadSkipBonesSakura[UNSIZED];
extern const int g_HeadSkipBonesWomanRin[UNSIZED];
extern const int g_HeadSkipBonesJinako[UNSIZED];
extern const int g_HeadSkipBonesRani[UNSIZED];
extern const int g_HeadSkipBones6And25[UNSIZED];
extern const int g_HeadSkipBones23And27[UNSIZED];
extern float D_089A8530;
extern float D_089A8534;
extern float D_08A282D0;
extern float D_08A282D4;
extern const double g_LookAtMinDistance;
extern const char g_BodySkipBonesJulius[UNSIZED];
extern const char g_BodySkipBones[UNSIZED];
}

struct LookDirection {
    int f0[4];
    Vec4 direction;
};

extern "C" {
extern LookDirection g_LookDirections1[11];
extern LookDirection g_LookDirections2[12];
extern LookDirection g_LookDirections3[15];
extern LookDirection g_LookDirections4[5];
extern LookDirection g_LookDirections5[16];
extern LookDirection g_LookDirections6[12];
extern LookDirection g_LookDirections7[7];
extern LookDirection g_LookDirections8[2];
extern LookDirection g_LookDirections9[4];
extern LookDirection g_LookDirections10[4];
extern LookDirection g_LookDirections11[8];
extern LookDirection g_LookDirections12[8];
extern LookDirection g_LookDirections13[5];
extern LookDirection g_LookDirections14[3];
}

inline void Set(Vec4 &v, float x, float y, float z, float w)
{
    v.x = x;
    v.y = y;
    v.z = z;
    v.w = w;
}

inline void SetNext(LookDirection &entry, float x, float y, float z, float w)
{
    Vec4 *direction = &entry.direction;
    direction->x = x;
    direction->y = y;
    direction->z = z;
    direction->w = w;
}

FORCE_INLINE void InitLookDirections()
{
    Set(g_LookDirections1[0].direction, 0.0f, 0.0f, 0.0f, 3.14f);
    SetNext(g_LookDirections1[1], -0.998f, 0.0f, 0.071f, 3.14f);
    SetNext(g_LookDirections1[2], 0.0f, 0.0f, 0.0f, 3.14f);
    SetNext(g_LookDirections1[3], -0.998f, 0.0f, 0.063f, 3.14f);
    SetNext(g_LookDirections1[4], 0.94f, 0.0f, 0.341f, 3.14f);
    SetNext(g_LookDirections1[5], 0.0f, 0.0f, 0.0f, 3.14f);
    SetNext(g_LookDirections1[6], 0.0f, 0.0f, 0.0f, 3.14f);
    SetNext(g_LookDirections1[7], 0.0f, 0.0f, 0.0f, 3.14f);
    SetNext(g_LookDirections1[8], -0.978f, 0.0f, 0.208f, 3.14f);
    SetNext(g_LookDirections1[9], 0.0f, 0.0f, 0.0f, 3.14f);
    SetNext(g_LookDirections1[10], -0.989f, 0.0f, 0.148f, 3.14f);
    Set(g_LookDirections2[0].direction, 0.0f, 0.0f, 0.0f, 3.14f);
    SetNext(g_LookDirections2[1], -0.89f, 0.0f, 0.456f, 3.14f);
    SetNext(g_LookDirections2[2], 0.0f, 0.0f, 0.0f, 3.14f);
    SetNext(g_LookDirections2[3], -0.972f, 0.0f, 0.237f, 3.14f);
    SetNext(g_LookDirections2[4], 0.0f, 0.0f, 0.0f, 3.14f);
    SetNext(g_LookDirections2[5], 0.993f, 0.54f, -0.117f, 3.14f);
    SetNext(g_LookDirections2[6], 0.0f, 0.0f, 0.0f, 3.14f);
    SetNext(g_LookDirections2[7], 0.901f, -0.38f, -0.433f, 3.14f);
    SetNext(g_LookDirections2[8], 0.0f, 0.0f, 0.0f, 3.14f);
    SetNext(g_LookDirections2[9], 0.0f, 0.0f, 0.0f, 3.14f);
    SetNext(g_LookDirections2[10], 0.0f, 0.0f, 0.0f, 3.14f);
    SetNext(g_LookDirections2[11], 0.0f, 0.0f, 0.0f, 3.14f);
    Set(g_LookDirections3[0].direction, 0.0f, 0.0f, 0.0f, 3.14f);
    SetNext(g_LookDirections3[1], -0.99f, 0.0f, 0.14f, 3.14f);
    SetNext(g_LookDirections3[2], 0.0f, 0.0f, 0.0f, 3.14f);
    SetNext(g_LookDirections3[3], -1.0f, 0.0f, 0.024f, 3.14f);
    SetNext(g_LookDirections3[4], 0.0f, 0.0f, 0.0f, 3.14f);
    SetNext(g_LookDirections3[5], -0.988f, 0.0f, -0.156f, 3.14f);
    SetNext(g_LookDirections3[6], 0.0f, 0.0f, 0.0f, 3.14f);
    SetNext(g_LookDirections3[7], 0.882f, 0.0f, 0.472f, 3.14f);
    SetNext(g_LookDirections3[8], 0.0f, 0.0f, 0.0f, 3.14f);
    SetNext(g_LookDirections3[9], 0.837f, 0.0f, 0.547f, 3.14f);
    SetNext(g_LookDirections3[10], 0.0f, 0.0f, 0.0f, 3.14f);
    SetNext(g_LookDirections3[11], -0.977f, 0.0f, 0.215f, 3.14f);
    SetNext(g_LookDirections3[12], 0.0f, 0.0f, 0.0f, 3.14f);
    SetNext(g_LookDirections3[13], 0.0f, 0.0f, 0.0f, 3.14f);
    SetNext(g_LookDirections3[14], 0.0f, 0.0f, 0.0f, 3.14f);
    Set(g_LookDirections4[0].direction, -0.999f, 0.0f, -0.05f, 3.14f);
    SetNext(g_LookDirections4[1], -0.949f, 0.0f, 0.314f, 3.14f);
    SetNext(g_LookDirections4[2], 0.0f, 0.0f, 0.0f, 3.14f);
    SetNext(g_LookDirections4[3], 1.0f, 0.0f, 0.008f, 3.14f);
    SetNext(g_LookDirections4[4], 0.0f, 0.0f, 0.0f, 3.14f);
    Set(g_LookDirections5[0].direction, -1.0f, 0.0f, 0.024f, 3.14f);
    SetNext(g_LookDirections5[1], -0.938f, 0.0f, 0.347f, 3.14f);
    SetNext(g_LookDirections5[2], -0.987f, 0.0f, 0.163f, 3.14f);
    SetNext(g_LookDirections5[3], 0.0f, 0.0f, 0.0f, 3.14f);
    SetNext(g_LookDirections5[4], 0.972f, 0.0f, -0.237f, 3.14f);
    SetNext(g_LookDirections5[5], 0.0f, 0.0f, 0.0f, 3.14f);
    SetNext(g_LookDirections5[6], 1.0f, 0.0f, 0.0f, 3.14f);
    SetNext(g_LookDirections5[7], 0.0f, 0.0f, 0.0f, 3.14f);
    SetNext(g_LookDirections5[8], 0.0f, 0.0f, 0.0f, 3.14f);
    SetNext(g_LookDirections5[9], 0.0f, 0.0f, 0.0f, 3.14f);
    SetNext(g_LookDirections5[10], -0.912f, 0.0f, 0.41f, 3.14f);
    SetNext(g_LookDirections5[11], 0.0f, 0.0f, 0.0f, 3.14f);
    SetNext(g_LookDirections5[12], 0.747f, 0.0f, -0.665f, 3.14f);
    SetNext(g_LookDirections5[13], 0.999f, 0.0f, -0.047f, 3.14f);
    SetNext(g_LookDirections5[14], 0.0f, 0.0f, 0.0f, 3.14f);
    SetNext(g_LookDirections5[15], -0.947f, 0.0f, -0.321f, 3.14f);
    Set(g_LookDirections6[0].direction, 0.0f, 0.0f, 0.0f, 3.14f);
    SetNext(g_LookDirections6[1], -1.0f, 0.0f, 0.008f, 3.14f);
    SetNext(g_LookDirections6[2], -0.837f, 0.0f, 0.547f, 3.14f);
    SetNext(g_LookDirections6[3], -0.819f, 0.0f, 0.574f, 3.14f);
    SetNext(g_LookDirections6[4], 0.0f, 0.0f, 0.0f, 3.14f);
    SetNext(g_LookDirections6[5], 1.0f, 0.0f, -0.008f, 3.14f);
    SetNext(g_LookDirections6[6], 0.984f, 0.0f, 0.178f, 3.14f);
    SetNext(g_LookDirections6[7], 0.996f, 0.0f, -0.094f, 3.14f);
}

void LookAt_StaticInitTables(void)
{
    InitLookDirections();
    SetNext(g_LookDirections6[8], 0.0f, 0.0f, 0.0f, 3.14f);
    SetNext(g_LookDirections6[9], -1.0f, 0.0f, 0.016f, 3.14f);
    SetNext(g_LookDirections6[10], -0.988f, 0.0f, -0.156f, 3.14f);
    SetNext(g_LookDirections6[11], -0.966f, 0.0f, -0.259f, 3.14f);
    Set(g_LookDirections7[0].direction, 0.0f, 0.0f, 0.0f, 3.14f);
    SetNext(g_LookDirections7[1], -0.997f, 0.0f, 0.079f, 3.14f);
    SetNext(g_LookDirections7[2], -0.92f, 0.0f, 0.391f, 3.14f);
    SetNext(g_LookDirections7[3], -0.94f, 0.0f, 0.341f, 3.14f);
    SetNext(g_LookDirections7[4], 0.99f, 0.0f, 0.138f, 3.14f);
    SetNext(g_LookDirections7[5], 0.964f, 0.0f, 0.266f, 3.14f);
    SetNext(g_LookDirections7[6], 0.997f, 0.0f, 0.079f, 3.14f);
    Set(g_LookDirections8[0].direction, 0.992f, 0.0f, 0.125f, 3.14f);
    SetNext(g_LookDirections8[1], 0.995f, 0.0f, -0.102f, 3.14f);
    Set(g_LookDirections9[0].direction, 1.0f, -1.0f, -0.008f, 3.14f);
    SetNext(g_LookDirections9[1], 0.966f, -1.0f, 0.259f, 3.14f);
    SetNext(g_LookDirections9[2], 0.801f, -1.0f, -0.599f, 3.14f);
    SetNext(g_LookDirections9[3], 0.956f, 0.0f, 0.294f, 3.14f);
    Set(g_LookDirections10[0].direction, 0.707f, 1.0f, 0.707f, 3.14f);
    SetNext(g_LookDirections10[1], 1.0f, -1.0f, -0.016f, 3.14f);
    SetNext(g_LookDirections10[2], 0.949f, 0.0f, 0.314f, 3.14f);
    SetNext(g_LookDirections10[3], 0.996f, 0.0f, 0.086f, 3.14f);
    Set(g_LookDirections11[0].direction, 0.0f, 1.0f, 0.0f, 3.14f);
    SetNext(g_LookDirections11[1], 0.0f, -1.0f, 0.0f, 3.14f);
    SetNext(g_LookDirections11[2], 0.0f, 0.5f, 0.0f, 3.14f);
    SetNext(g_LookDirections11[3], 0.0f, -0.5f, 0.0f, 3.1f);
    SetNext(g_LookDirections11[4], 0.707f, 0.0f, 0.707f, 3.14f);
    SetNext(g_LookDirections11[5], 0.707f, 0.0f, -0.707f, 3.14f);
    SetNext(g_LookDirections11[6], 0.707f, 0.0f, 0.707f, 3.14f);
    SetNext(g_LookDirections11[7], 0.753f, 0.0f, -0.658f, 3.14f);
    Set(g_LookDirections12[0].direction, 0.0f, 0.0f, 0.0f, 3.14f);
    SetNext(g_LookDirections12[1], 0.0f, 0.0f, 0.0f, 3.14f);
    SetNext(g_LookDirections12[2], 0.997f, 0.0f, -0.079f, 3.14f);
    SetNext(g_LookDirections12[3], 1.0f, 0.0f, -0.008f, 3.14f);
    SetNext(g_LookDirections12[4], 1.0f, 0.48f, 0.032f, 3.14f);
    SetNext(g_LookDirections12[5], 0.954f, 0.0f, 0.3f, 3.14f);
    SetNext(g_LookDirections12[6], 1.0f, 0.0f, 0.016f, 3.14f);
    SetNext(g_LookDirections12[7], 1.0f, 0.0f, 0.016f, 3.14f);
    Set(g_LookDirections13[0].direction, 0.899f, 0.0f, -0.439f, 3.14f);
    SetNext(g_LookDirections13[1], 1.0f, 0.0f, 0.024f, 3.14f);
    SetNext(g_LookDirections13[2], 0.998f, 0.0f, -0.071f, 3.14f);
    SetNext(g_LookDirections13[3], 1.0f, 0.0f, 0.016f, 3.14f);
    SetNext(g_LookDirections13[4], -0.637f, 0.48f, 0.771f, 3.14f);
    Set(g_LookDirections14[0].direction, 0.956f, 0.0f, -0.294f, 3.14f);
    SetNext(g_LookDirections14[1], 1.0f, 0.0f, 0.008f, 3.14f);
    SetNext(g_LookDirections14[2], 1.0f, 0.0f, 0.0f, 3.14f);
}

static inline void ClearXYZ(Vec4 *vector)
{
    vector->x = 0.0f;
    vector->y = 0.0f;
    vector->z = 0.0f;
}

ActorMotion *LookAt_Ctor(ActorMotion *motion)
{
    motion->vtable = LookAt_vtable;
    motion->model = 0;
    motion->actor = 0;
    LookTurn_Ctor(&motion->pitch);
    LookTurn_Ctor(&motion->yaw);
    LookTurn_Ctor(&motion->body);
    Mat4 *headBone = &motion->headBone;
    ClearXYZ(&motion->ownerPos);
    ClearXYZ(&motion->ownerRot);
    ClearXYZ(&motion->fC0);
    ClearXYZ(&motion->headAngles);
    ClearXYZ(&motion->position);
    ClearXYZ(&motion->rotation);
    ClearXYZ(&motion->targetPoint);
    Mat4 *bodyBone = &motion->bodyBone;
    Mat4 *bone3 = &motion->bone3;
    Mat4Rows *headMatrix = &motion->headMatrix;
    ClearXYZ(&motion->targetAngles);
    motion->state = -1;
    motion->savedState = -1;
    motion->targetId = -1;
    motion->bodyTurned = 0;
    motion->rangeSq = 9.0f;
    motion->savedRangeSq = 9.0f;
    motion->flags = 0;
    motion->ignoreRange = 0;
    motion->hasTarget = 1;
    motion->disabled = 0;
    motion->savedDisabled = 0;
    motion->held = 0;
    motion->active = 0;
    motion->suspended = 0;
    Vfpu_Mat4Identity(headBone);
    Vfpu_Mat4Identity(bodyBone);
    Vfpu_Mat4Identity(bone3);
    Vfpu_Mat4Identity(headMatrix);
    motion->f250 = 0.0f;
    motion->f254 = 0.0f;
    motion->f258 = 0.0f;
    motion->f25C = 0.0f;
    motion->f260 = 0.0f;
    LookParams_Ctor(motion->f264);
    motion->motionId = -1;
    motion->pendingFlags = 0;
    MotionKeys_Ctor((MotionKeys *)motion->motionKeys);
    return motion;
}

void LookAt_Dtor(ActorMotion *motion, int flags)
{
    if (motion) {
        motion->vtable = LookAt_vtable;
        MotionKeys_Dtor((MotionKeys *)motion->motionKeys, 2);
        motion->vtable = D_08A2D478;
        if (flags & 1)
            Mem_Free(motion);
    }
}

void LookAt_Release(ActorMotion *motion)
{
}

static inline void SetForward(Vec4 *vector)
{
    vector->x = 0.0f;
    vector->y = 0.0f;
    vector->z = 1.0f;
}

static inline void RotateForward(Vec4 *direction, const Vec4 *rotation)
{
    Vec4 vector;
    Mat4 matrix;
    SetForward(&vector);
    vector.w = 1.0f;
    Vec4 *axis = &vector;
    Vfpu_Mat4Identity(&matrix);
    sceVfpuMatrix4RotY(&matrix, &matrix, rotation->y);
    Vfpu_Mat4TransformVec4(axis, &matrix, axis);
    direction->x = vector.x;
    direction->z = vector.z;
}

void LookAt_RefreshTarget(ActorMotion *motion, const Vec4 *position, const Vec4 *rotation)
{
    if (motion->charaId >= 0) {
        Vec4 forward __attribute__((aligned(16)));
        Vec4 angles;
        LookAt_UpdateTarget(motion, (const Pos3W *)position, (const Pos3W *)rotation);
        Vec4 *direction = &forward;
        SetForward(direction);
        RotateForward(&forward, rotation);
        angles.x = 0.0f;
        LookAt_GetAngle(0, (const Vec3 *)&motion->position, (const Vec3 *)position, rotation, &angles.x);
        angles.y = 0.0f;
        LookAt_GetAngle(1, (const Vec3 *)&motion->position, (const Vec3 *)position, rotation, &angles.y);
        LookAt_ReadHeadPose(motion, motion->model);
        motion->pitch.goal = motion->headAngles.x;
        motion->yaw.goal = motion->headAngles.y;
    }
}

void LookAt_SetPendingFlag1(ActorMotion *motion)
{
    motion->pendingFlags |= 1;
}

void LookAt_ClearPendingFlag1(ActorMotion *motion)
{
    motion->pendingFlags &= ~1;
}

void LookAt_Suspend(ActorMotion *motion)
{
    if (!motion->suspended) {
        motion->savedState = motion->state;
        motion->savedRangeSq = motion->rangeSq;
        LookAt_SetHold(motion);
        motion->active = 0;
        motion->savedDisabled = motion->disabled;
        LookAt_SetRange(motion, 1000.0f);
        motion->disabled = 0;
        motion->state = LOOK_AT_ANGLES;
        motion->targetAngles.x = 0.0f;
        motion->targetAngles.y = 0.0f;
        motion->targetAngles.z = 0.0f;
        motion->ignoreRange = 1;
        motion->suspended = 1;
        LookAt_ReadHeadPose(motion, motion->model);
    }
}

void LookAt_Reset(ActorMotion *motion)
{
    float pitch = motion->headAngles.x;
    float yaw = motion->headAngles.y;
    motion->pitch.origin = pitch;
    motion->pitch.goal = pitch;
    motion->pitch.current = 0.0f;
    motion->yaw.origin = yaw;
    motion->yaw.goal = yaw;
    motion->yaw.current = 0.0f;
    LookAt_SetRange(motion, 3.0f);
    LookAt_SetMode(motion, LOOK_AT_NONE);
}

void LookAt_SetMode(ActorMotion *motion, int state)
{
    motion->state = state;
}

void LookAt_StartMode(ActorMotion *motion, int state, const Vec3W *position, const Vec3W *rotation)
{
    motion->state = state;
    *(Vec3W *)&motion->position = *position;
    *(Vec3W *)&motion->rotation = *rotation;
    LookAt_RefreshTarget(motion, &motion->ownerPos, &motion->ownerRot);
}

void LookAt_SetActorTarget(ActorMotion *motion, int actorId)
{
    motion->targetId = actorId;
    motion->state = LOOK_AT_ACTOR;
    motion->active = 1;
}

void LookAt_StartActorTarget(ActorMotion *motion, int actorId, const Vec3W *position, const Vec3W *rotation)
{
    motion->targetId = actorId;
    *(Vec3W *)&motion->position = *position;
    *(Vec3W *)&motion->rotation = *rotation;
    motion->active = 1;
    LookAt_RefreshTarget(motion, &motion->ownerPos, &motion->ownerRot);
}

void LookAt_SetRange(ActorMotion *motion, float range)
{
    motion->rangeSq = range * range;
}

void LookAt_SetPointTarget(ActorMotion *motion, const Vec3W *point)
{
    *(Vec3W *)&motion->targetPoint = *point;
    motion->state = LOOK_AT_POINT;
    motion->active = 1;
}

void LookAt_Disable(ActorMotion *motion)
{
    motion->disabled = 1;
}

void LookAt_Enable(ActorMotion *motion)
{
    motion->disabled = 0;
}

void LookAt_EnablePitch(ActorMotion *motion)
{
    motion->flags &= ~LOOK_AT_PITCH_OFF;
}

void LookAt_DisablePitch(ActorMotion *motion)
{
    motion->flags |= LOOK_AT_PITCH_OFF;
}

void LookAt_EnableYaw(ActorMotion *motion)
{
    motion->flags &= ~LOOK_AT_YAW_OFF;
}

void LookAt_DisableYaw(ActorMotion *motion)
{
    motion->flags |= LOOK_AT_YAW_OFF;
}

void LookAt_ClearHold(ActorMotion *motion)
{
    motion->flags &= ~LOOK_AT_HOLD;
}

void LookAt_SetHold(ActorMotion *motion)
{
    motion->flags |= LOOK_AT_HOLD;
}

void LookAt_ClearTurning(ActorMotion *motion)
{
    motion->flags &= ~LOOK_AT_TURNING;
}

void LookAt_SetTurning(ActorMotion *motion)
{
    motion->flags |= LOOK_AT_TURNING;
}

void LookAt_EnableBody(ActorMotion *motion)
{
    motion->flags &= ~LOOK_AT_BODY_OFF;
}

void LookAt_DisableBody(ActorMotion *motion)
{
    motion->flags |= LOOK_AT_BODY_OFF;
}

void LookAt_UseActorMatrix(ActorMotion *motion)
{
    motion->flags &= ~LOOK_AT_BONE_MATRIX;
}

void LookAt_UseBoneMatrix(ActorMotion *motion)
{
    motion->flags |= LOOK_AT_BONE_MATRIX;
}

inline void StartEase(MotionAxis *axis, float target, int time, int ease, const float &headAngle)
{
    axis->elapsed = 0;
    axis->duration = time;
    axis->ease = ease;
    axis->start = axis->current;
    axis->target = target;
    axis->base = headAngle + axis->current;
}

void LookAt_SetAngles(ActorMotion *motion, int time, int ease, float x, float y, float z)
{
    int state = LOOK_AT_ANGLES;
    motion->targetAngles.x = x;
    motion->targetAngles.y = y;
    motion->targetAngles.z = z;
    motion->state = state;
    motion->active = 1;
    float pitch = x;
    StartEase(&motion->pitch, pitch, time, ease, motion->headAngles.x);
    float yaw = y;
    StartEase(&motion->yaw, yaw, time, ease, motion->headAngles.y);
    if (time <= 0) {
        motion->pitch.current = pitch;
        motion->yaw.current = yaw;
    }
}

void LookAt_SyncToPose(ActorMotion *motion)
{
    LookAt_ReadHeadPose(motion, motion->model);
    LookAt_ResetTurns(motion);
    LookAt_ReadBodyYaw(motion);
}

void LookAt_Hold(ActorMotion *motion)
{
    motion->held = 1;
}

void LookAt_Unhold(ActorMotion *motion)
{
    motion->held = 0;
}

int LookAt_IsTurnDone(ActorMotion *motion)
{
    int done = 0;
    if (LookTurn_IsDone(&motion->yaw) && LookTurn_IsDone(&motion->pitch))
        done = 1;
    return done & 0xFF;
}

inline void UpdateAngle(ActorMotion *motion, float &headAngle, float &origin, float angle)
{
    if (!(Angle_AbsDiff(angle, headAngle) < 1.5f) || (motion->flags & LOOK_AT_HOLD) || motion->ignoreRange) {
        headAngle = angle;
        origin = angle;
    }
}

inline void CopyHeadMatrix(Mat4Rows *out, const Mat4Rows *head, const ActorMotion *motion)
{
    if (head) {
        out->x = head->x;
        out->y = motion->headMatrix.y;
        out->z = motion->headMatrix.z;
        out->w = motion->headMatrix.w;
    }
}

void LookAt_ReadHeadPose(ActorMotion *motion, Model *model)
{
    if (!model)
        return;
    Mat4Rows matrix;
    Mat4Rows *head = &motion->headMatrix;
    Vfpu_Mat4Identity(head);
    if (motion->actor && !(motion->flags & LOOK_AT_HOLD))
        *(Mat4 *)head = Actor_GetHeadMatrix(motion->actor);
    else
        Model_GetWorldMatrixById(motion->model, LOOK_AT_BONE_HEAD, head);
    CopyHeadMatrix(&matrix, head, motion);
    float angle = Angle_Wrap360(Angle_ToDeg(Mat4_GetPitch((const Mat4 *)&matrix)));
    UpdateAngle(motion, motion->headAngles.x, motion->pitch.origin, angle);
    CopyHeadMatrix(&matrix, head, motion);
    angle = Angle_Wrap360(Angle_ToDeg(Mat4_GetYaw(&matrix)));
    UpdateAngle(motion, motion->headAngles.y, motion->yaw.origin, angle);
    CopyHeadMatrix(&matrix, head, motion);
    float roll = func_089952BC(Angle_ToDeg(Mat4_GetRoll(&matrix)));
    if (!(Angle_AbsDiff(roll, motion->headAngles.z) < 1.5f) || (motion->flags & LOOK_AT_HOLD) || motion->ignoreRange)
        motion->headAngles.z = roll;
}

void LookAt_UpdateTargetStub(ActorMotion *motion)
{
}

void LookAt_SyncBody(ActorMotion *motion)
{
    if (LookAt_IsMotionAllowed(motion) && LookAt_IsBodyAllowed(motion))
        LookAt_ReadBodyYaw(motion);
}

void LookAt_ApplyPendingSync(ActorMotion *motion)
{
    if (motion->pendingFlags & LOOK_AT_PENDING_SYNC) {
        if (motion->model) {
            LookAt_ReadHeadPose(motion, motion->model);
            LookAt_ResetTurns(motion);
            LookAt_ReadBodyYaw(motion);
        }
        motion->pendingFlags = motion->pendingFlags & ~LOOK_AT_PENDING_SYNC;
    }
}

inline void ResetTurn(MotionAxis *axis, float origin)
{
    axis->origin = origin;
    axis->current = 0.0f;
    axis->elapsed = 0;
    axis->duration = 0;
    axis->start = 0.0f;
    axis->base = 0.0f;
    axis->goal = 0.0f;
    axis->target = 0.0f;
}

void LookAt_ResetTurns(ActorMotion *motion)
{
    ResetTurn(&motion->pitch, motion->headAngles.x);
    ResetTurn(&motion->yaw, motion->headAngles.y);
}

void LookAt_ReadBodyYaw(ActorMotion *motion)
{
    Mat4 matrix;
    int bone = Model_FindBoneIndex(motion->model, LOOK_AT_BONE_BODY);
    Model_GetBoneWorldMatrix(motion->model, (void *)bone, &matrix);
    motion->body.origin = Mat4_GetYaw(&matrix) * RAD_TO_DEG;
    motion->body.current = 0.0f;
}

float LookAt_GetMatrixYawDeg(ActorMotion *motion, const Mat4 *matrix)
{
    return Mat4_GetYaw((void *)matrix) * RAD_TO_DEG;
}

void LookAt_ApplyBones(ActorMotion *motion, Model *model)
{
    LookAt_ReadHeadPose(motion, model);
    if (!(motion->flags & LOOK_AT_YAW_OFF) && !(motion->flags & LOOK_AT_TURNING) && motion->hasTarget == 1)
        LookAt_ApplyBody(motion);
    else
        LookAt_SyncBody(motion);
    LookAt_ApplyHead(motion);
}

void LookAt_SkipBonesStubA(ActorMotion *motion, Model *model)
{
}

void LookAt_SkipBonesStubB(ActorMotion *motion, Model *model)
{
}

int LookAt_IsMotionAllowed(ActorMotion *motion)
{
    if (!motion->model)
        return 0;

    int motionId = motion->motionId;
    int allowed = 1;
    switch (motionId) {
    case 0x36:
    case 0x37:
    case 0x3B:
    case 0x3C:
    case 0x52:
    case 0x3F0:
        allowed = 0;
        break;
    case 0x38:
    case 0x39:
    case 0x3A:
    case 0x3D:
    case 0x3E:
    case 0x3F:
    case 0x40:
    case 0x41:
    case 0x42:
    case 0x43:
    case 0x44:
    case 0x45:
    case 0x46:
    case 0x47:
    case 0x48:
    case 0x49:
    case 0x4A:
    case 0x4B:
    case 0x4C:
    case 0x4D:
    case 0x4E:
    case 0x4F:
    case 0x50:
    case 0x51:
        break;
    }

    if (motion->charaId == 0x99 && motionId >= 0xAB && motionId < 0xAE)
        allowed = 0;
    return allowed;
}

int LookAt_IsBodyAllowed(ActorMotion *motion)
{
    if (!motion->model || (motion->flags & LOOK_AT_BODY_OFF))
        return 0;
    int allowed = 1;
    switch (motion->motionId) {
    case 13:
    case 14:
    case 40:
    case 41:
    case 42:
        allowed = 0;
    }
    if (!allowed)
        LookAt_ReadBodyYaw(motion);
    return allowed;
}

int LookAt_IsActive(ActorMotion *motion)
{
    int active = 0;
    if (motion->state != LOOK_AT_NONE && motion->disabled != 1 && motion->held != 1 &&
        (motion->actor->id < 0x39 || motion->actor->id >= 0x98) &&
        (motion->pitch.current != 0.0f || motion->yaw.current != 0.0f || motion->state != LOOK_AT_ANGLES))
        active = 1;
    return active & 0xFF;
}

void LookAt_GetAngle(int mode, const Vec3 *from, const Vec3 *to, const void *unused, float *out)
{
    switch (mode) {
    case 0:
        *out = Angle_GetPitch(from->x - to->x, from->y - to->y, from->z - to->z);
        break;
    case 1:
        *out = Angle_FromXZ(from->x - to->x, from->y - to->y, from->z - to->z);
        break;
    }
}

void LookAt_FilterTarget(Vec3 *output, const Vec3 *from, const Vec3 *to)
{
    float deltaX = from->x - to->x;
    float distanceX = (float)fabs(deltaX);
    float deltaY = from->y - to->y;
    float distanceY = (float)fabs(deltaY);
    float deltaZ = from->z - to->z;

    output->x = from->x;
    output->y = from->y;
    float distanceZ = (float)fabs(deltaZ);
    output->z = from->z;

    float tolerance = 0.1f;
    if (!(distanceX < tolerance))
        output->x = to->x;
    if (!(distanceY < tolerance))
        output->y = to->y;
    if (!(distanceZ < tolerance))
        output->z = to->z;
}

struct TriggerMarker {
    char pad0[0x28];
    int id;

    short GetId() const { return id & 0xFFFF; }
};

inline void FollowValue(float &value, const float &target)
{
    if (!(__builtin_allegrex_abs_s(value - target) < 0.1f))
        value = target;
}

inline void FollowAngle(float &angle, const float &target)
{
    if (!(Angle_AbsDiff(angle, target) < 2.0f))
        angle = target;
}

void LookAt_UpdateTarget(ActorMotion *motion, const Pos3W *pos, const Pos3W *rot)
{
    FollowValue(motion->ownerPos.x, pos->x);
    FollowValue(motion->ownerPos.y, pos->y);
    FollowValue(motion->ownerPos.z, pos->z);
    Pos3W degrees;
    Pos3W *unused = &degrees;
    degrees.x = rot->x * RAD_TO_DEG;
    degrees.y = rot->y * RAD_TO_DEG;
    degrees.z = rot->z * RAD_TO_DEG;
    FollowAngle(motion->ownerRot.x, degrees.x);
    FollowAngle(motion->ownerRot.y, degrees.y);
    FollowAngle(motion->ownerRot.z, degrees.z);
    motion->hasTarget = 0;
    switch (motion->state) {
    case LOOK_AT_AUTO:
        if (motion->charaId == CHARA_MAN || motion->charaId == CHARA_WOMAN || motion->charaId == 13) {
            if (!Field_IsActive())
                break;
            TriggerMarker *trigger = (TriggerMarker *)FieldTrigger_GetCurrent();
            if (!trigger)
                break;
            AreaShape *shape = (AreaShape *)AreaShape_FindById(trigger->GetId());
            if (!shape)
                break;
            if (!shape->owner)
                break;
            Pos3W filtered, head;
            Pos3W *position = (Pos3W *)&motion->position;
            Actor_GetHeadPos((Actor *)shape->owner, &head);
            LookAt_FilterTarget((Vec3 *)&filtered, (const Vec3 *)position, (const Vec3 *)&head);
            *position = filtered;
            motion->hasTarget = 1;
        } else {
            Actor *player = Actor_FindById(g_Save.playerId);
            if (player) {
                Pos3W filtered, head;
                Pos3W *position = (Pos3W *)&motion->position;
                Actor_GetHeadPos(player, &head);
                LookAt_FilterTarget((Vec3 *)&filtered, (const Vec3 *)position, (const Vec3 *)&head);
                *position = filtered;
            }
            motion->hasTarget = 1;
        }
        break;
    case LOOK_AT_POINT: {
        Pos3W filtered;
        Pos3W *position = (Pos3W *)&motion->position;
        LookAt_FilterTarget((Vec3 *)&filtered, (const Vec3 *)position, (const Vec3 *)&motion->targetPoint);
        *position = filtered;
        motion->hasTarget = 1;
        break;
    }
    case LOOK_AT_ACTOR:
        Actor *target = Actor_FindById(motion->targetId);
        if (target) {
            Pos3W filtered, head;
            Pos3W *position = (Pos3W *)&motion->position;
            Actor_GetHeadPos(target, &head);
            LookAt_FilterTarget((Vec3 *)&filtered, (const Vec3 *)position, (const Vec3 *)&head);
            *position = filtered;
            motion->hasTarget = 1;
        }
        break;
    }
    LookAt_UpdateTargetStub(motion);
}

struct __attribute__((aligned(16))) BoneMatrix {
    Vec4 x, y, z, position;
};

void LookAt_ApplyHead(ActorMotion *motion)
{
    if (LookAt_IsMotionAllowed(motion)) {
        int part = LOOK_AT_BONE_HEAD;
        int bone = Model_FindBoneIndex(motion->model, part);
        BoneMatrix matrix;
        Vec4 position;
        Model_GetBoneWorldMatrix(motion->model, (void *)bone, &matrix);
        position = matrix.position;
        Vfpu_Mat4Identity(&matrix);
        if (!(motion->flags & LOOK_AT_PITCH_OFF))
            sceVfpuMatrix4RotX(&matrix, &matrix, (motion->pitch.origin + motion->pitch.current) * DEG_TO_RAD);
        else
            sceVfpuMatrix4RotX(&matrix, &matrix, motion->headAngles.x * DEG_TO_RAD);
        if (!(motion->flags & LOOK_AT_YAW_OFF))
            sceVfpuMatrix4RotY(&matrix, &matrix, (motion->yaw.origin + motion->yaw.current) * DEG_TO_RAD);
        else
            sceVfpuMatrix4RotY(&matrix, &matrix, motion->headAngles.y * DEG_TO_RAD);
        sceVfpuMatrix4RotZ(&matrix, &matrix, motion->headAngles.z * DEG_TO_RAD);
        Vfpu_Mat4Scale(&matrix, &matrix, 0.01f);
        matrix.position = position;
        Model_SetBoneWorldMatrix(motion->model, (void *)bone, &matrix);
        switch (motion->charaId) {
        case CHARA_SAKURA:
            Model_RebuildBonesSkipping((int)motion->model, part, (unsigned int)g_HeadSkipBonesSakura, 3);
            break;
        case CHARA_WOMAN:
        case CHARA_RIN:
            if (motion->yaw.current <= 5.0f && motion->yaw.current >= -5.0f && motion->pitch.current != 0.0f)
                Model_RebuildBonesSkipping((int)motion->model, part, (unsigned int)g_HeadSkipBonesWomanRin, 4);
            else
                Model_RebuildBonesSkipping((int)motion->model, part, 0, 0);
            break;
        case CHARA_JINAKO:
            Model_RebuildBonesSkipping((int)motion->model, part, (unsigned int)g_HeadSkipBonesJinako, 2);
            break;
        case CHARA_RANI:
            Model_RebuildBonesSkipping((int)motion->model, part, (unsigned int)g_HeadSkipBonesRani, 3);
            break;
        case 6:
        case 25:
            Model_RebuildBonesSkipping((int)motion->model, part, (unsigned int)g_HeadSkipBones6And25, 6);
            break;
        case 23:
        case 27:
            Model_RebuildBonesSkipping((int)motion->model, part, (unsigned int)g_HeadSkipBones23And27, 1);
            break;

        default:
            Model_RebuildBonesSkipping((int)motion->model, part, 0, 0);
            break;
        }
    }
}

void LookAt_StaticInit(void)
{
    D_08A282D0 = D_089A8530 * 0.125f;
    D_08A282D4 = D_089A8534 / 3.0f;
}

void LookAt_Init(ActorMotion *motion, float range, Model *model, Actor *actor, int charaId)
{
    motion->model = model;
    motion->actor = actor;
    LookAt_ReadHeadPose(motion, model);
    float pitch = motion->headAngles.x;
    float yaw = motion->headAngles.y;
    motion->pitch.origin = pitch;
    motion->pitch.goal = pitch;
    motion->pitch.current = 0.0f;
    motion->yaw.origin = yaw;
    motion->yaw.goal = yaw;
    motion->yaw.current = 0.0f;
    LookAt_SetRange(motion, range);
    LookAt_SetMode(motion, LOOK_AT_NONE);
    motion->charaId = charaId;
}

void LookAt_UpdateBones(ActorMotion *motion, Model *model)
{
    LookAt_ApplyPendingSync(motion);
    if (model) {
        if (model->motion)
            motion->motionId = ((int *)model->motion)[1];
        void *head = Model_GetBoneMatrix(model, Model_FindBone(model, LOOK_AT_BONE_HEAD));
        void *body = Model_GetBoneMatrix(model, Model_FindBone(model, LOOK_AT_BONE_BODY));
        void *bone3 = Model_GetBoneMatrix(model, Model_FindBone(model, 3));
        if (head && body && bone3) {
            memcpy(&motion->headBone, head, sizeof(Mat4));
            memcpy(&motion->bodyBone, body, sizeof(Mat4));
            memcpy(&motion->bone3, bone3, sizeof(Mat4));
        }
    }
    if (!(g_GameState.flags & GAME_FIELD_SUSPENDED)) {
        if (!LookAt_IsActive(motion))
            LookAt_SyncBody(motion);
        else
            LookAt_ApplyBones(motion, model);
    } else {
        LookAt_SkipBonesStubA(motion, model);
        LookAt_SkipBonesStubB(motion, model);
    }
}

void LookAt_Resume(ActorMotion *motion)
{
    if (motion->suspended) {
        motion->active = 0;
        motion->disabled = motion->savedDisabled;
        LookAt_SetRange(motion, 3.0f);
        LookAt_SyncToPose(motion);
        LookAt_ClearHold(motion);
        LookAt_EnablePitch(motion);
        LookAt_EnableYaw(motion);
        LookAt_EnableBody(motion);
        int state = motion->savedState;
        float rangeSq = motion->savedRangeSq;
        motion->state = state;
        motion->rangeSq = rangeSq;
        motion->ignoreRange = 0;
        motion->suspended = 0;
        LookAt_ReadHeadPose(motion, motion->model);
    }
}

inline void SetForward(Vec3WA &v)
{
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 1.0f;
}

static inline void GetFacingAndWanted(ActorMotion *motion, Vec3 &facing, Vec3 &wanted)
{
    facing.x = 0.0f;
    facing.y = 0.0f;
    facing.z = -1.0f;
    if (motion->state == LOOK_AT_ANGLES) {
        facing = Angle_RotateY(&facing, motion->yaw.base);
        wanted = Angle_RotateY(&facing, Angle_Diff(motion->yaw.goal, motion->yaw.base));
    } else {
        facing = Angle_RotateY(&facing, motion->ownerRot.y);
        wanted.x = motion->position.x - motion->ownerPos.x;
        wanted.y = motion->position.y - motion->ownerPos.y;
        wanted.z = motion->position.z - motion->ownerPos.z;
    }
}

FORCE_INLINE void TurnTowardsTarget(
    ActorMotion *motion, const Vec3WA *pos, const Vec3WA *rot, const float &pitch, float &yaw)
{
    bool pitchInRange = false, yawInRange;
    if (motion->state != LOOK_AT_ANGLES) {
        if (Angle_AbsDiff(motion->headAngles.x, pitch) < 60.0f)
            pitchInRange = true;
        else if (motion->flags & LOOK_AT_HOLD)
            pitchInRange = true;
    } else {
        pitchInRange = true;
    }
    yawInRange = true;
    yaw = 0.0f;
    if (motion->state == LOOK_AT_ANGLES) {
        yaw = motion->headAngles.y + motion->targetAngles.y;
    } else {
        LookAt_GetAngle(1, (const Vec3 *)&motion->position, (const Vec3 *)pos, rot, &yaw);
        yaw = Angle_Wrap360(yaw);
    }
    if (motion->state != LOOK_AT_ANGLES) {
        Vec3WA offset;
        float x = motion->position.x - pos->x, z = motion->position.z - pos->z;
        offset.x = x;
        offset.y = 0.0f;
        offset.z = z;
        float offsetSq = LengthSquared(offset);
        float limitSq = motion->ignoreRange && motion->active ? 1000000.0f : motion->rangeSq;
        if (offsetSq > limitSq || !motion->hasTarget) {
            pitchInRange = false;
            yawInRange = false;
        }
        if (!LookTurn_IsInRange(&motion->yaw) && !motion->ignoreRange) {
            pitchInRange = false;
            yawInRange = false;
        }
    }
    if (motion->state != LOOK_AT_ANGLES) {
        if (Angle_IsFar(motion->pitch.goal, pitch, 1.0f) && pitchInRange)
            motion->pitch.goal = pitch;
    } else {
        motion->pitch.goal = pitch;
    }
    bool returnAtLimit = !(motion->flags & LOOK_AT_HOLD);
    float distance = Angle_Diff(Angle_Wrap360(motion->pitch.origin + motion->pitch.current), motion->pitch.goal);
    if (motion->state != LOOK_AT_ANGLES) {
        if (fabs(distance) > g_LookAtMinDistance || !pitchInRange) {
            bool negative = distance < 0.0f;
            LookTurn_StepPitch(&motion->pitch, !negative, pitchInRange, returnAtLimit);
        }
    } else {
        bool rising = motion->pitch.start > motion->pitch.target;
        LookTurn_EasePitch(&motion->pitch, !rising, pitchInRange);
    }
    motion->yaw.goal = yaw;
    {
        Vec3 facing, wanted;
        GetFacingAndWanted(motion, facing, wanted);
        bool returnAtLimit = !(motion->flags & LOOK_AT_HOLD);
        int dir = TURN_DIR_POSITIVE;
        if (!((facing.z * wanted.x - facing.x * wanted.z) < 0.0f))
            dir = TURN_DIR_NEGATIVE;
        if (motion->state == LOOK_AT_ANGLES)
            LookTurn_EaseYaw(&motion->yaw, dir, yawInRange);
        else
            LookTurn_StepYaw(&motion->yaw, dir, yawInRange, returnAtLimit);
    }
}

void LookAt_Update(ActorMotion *motion, const Vec3WA *pos, const Vec3WA *rot, float range)
{
    if (motion->charaId < 0)
        return;
    Vec3WA angles;
    angles.x = 0.0f;
    angles.y = 0.0f;
    angles.z = 0.0f;
    Vec3WA forward;
    float pitch, yaw;
    Mat4 matrix __attribute__((aligned(16)));
    Mat4 actorMatrix __attribute__((aligned(16)));
    if (motion->model) {
        if (motion->actor && !(motion->flags & LOOK_AT_HOLD)) {
            actorMatrix = Actor_GetBodyMatrix(motion->actor);
            const Mat4 &words = actorMatrix;
            matrix = words;
        } else {
            Model_GetWorldMatrixById(motion->model, LOOK_AT_BONE_BODY, &matrix);
        }
        angles.x = Mat4_GetPitch(&matrix);
        angles.y = Mat4_GetYaw(&matrix);
    }
    LookAt_UpdateTarget(motion, (const Pos3W *)pos, (const Pos3W *)&angles);
    LookAt_SetRange(motion, range);
    Vec3WA *unused = &forward;
    SetForward(forward);
    {
        Vec4A direction;
        Mat4Rows rotation;
        direction.x = 0.0f;
        direction.y = 0.0f;
        direction.z = 1.0f;
        direction.w = 1.0f;
        Vec4A *vector = &direction;
        Vfpu_Mat4Identity(&rotation);
        sceVfpuMatrix4RotY(&rotation, &rotation, rot->y);
        Vfpu_Mat4TransformVec4(vector, &rotation, vector);
        forward.x = direction.x;
        forward.z = direction.z;
    }
    pitch = 0.0f;
    if (motion->state == LOOK_AT_ANGLES)
        pitch = motion->headAngles.x + motion->targetAngles.x;
    else
        LookAt_GetAngle(0, (const Vec3 *)&motion->position, (const Vec3 *)pos, rot, &pitch);
    TurnTowardsTarget(motion, pos, rot, pitch, yaw);
}

union BodyMatrix {
    Mat4 words;
    Mat4Rows rows;
};

inline float Round(float value)
{
    return floor(value + 0.5f);
}

inline float Abs(float value)
{
    return __builtin_allegrex_abs_s(value);
}

// The body follows once the head is turned by more than 30 degrees.

void LookAt_ApplyBody(ActorMotion *motion)
{
    if (!LookAt_IsMotionAllowed(motion))
        return;
    if (!LookAt_IsBodyAllowed(motion))
        return;
    int boneId = LOOK_AT_BONE_BODY;
    BodyMatrix matrix, actorMatrix;
    void *bone = (void *)Model_FindBoneIndex(motion->model, boneId);
    if (LOOK_AT_BONE_MATRIX & motion->flags) {
        Model_GetBoneWorldMatrix(motion->model, bone, &matrix);
    } else if (motion->actor && !(motion->flags & LOOK_AT_HOLD)) {
        actorMatrix.words = Actor_GetBodyMatrix(motion->actor);
        Mat4 *words = &actorMatrix.words;
        matrix.words = *words;
    } else {
        Model_GetBoneWorldMatrix(motion->model, bone, &matrix);
    }
    float bodyYaw = LookAt_GetMatrixYawDeg(motion, (const Mat4 *)&matrix);
    float bodyTurn;
    bool returnAtLimit;
    if (Abs(Angle_Diff(Round(motion->yaw.origin + motion->yaw.current), Round(bodyYaw))) - 30.0f <= 0.0f) {
        bodyTurn = 0.0f;
        returnAtLimit = !(motion->flags & LOOK_AT_HOLD);
    } else {
        BodyMatrix boneMatrix;
        Model_GetBoneWorldMatrix(motion->model, bone, &boneMatrix);
        float boneYaw = RAD_TO_DEG * Mat4_GetYaw(&boneMatrix);
        bodyTurn = Angle_Diff(Round(motion->yaw.origin + motion->yaw.current), Round(boneYaw));
        float distance = Abs(bodyTurn), reach = 30.0f, limit = 60.0f;
        returnAtLimit = !(motion->flags & LOOK_AT_HOLD);
        if (distance - reach <= 0.0f)
            bodyTurn = 0.0f;
        else {
            if (limit < distance)
                reach += (distance - limit);
            if (bodyTurn > 0.0f)
                bodyTurn -= reach;
            else
                bodyTurn += reach;
        }
    }
    motion->body.origin = bodyYaw;
    bool returns = returnAtLimit;
    motion->body.goal = bodyTurn + bodyYaw;
    LookTurn_StepYaw(&motion->body, motion->yaw.yawDir, LookTurn_IsInRange(&motion->yaw), returns);
    if (bodyTurn != 0.0f) {
        if (++motion->bodyTurned > 0)
            motion->bodyTurned = 1;
    } else
        motion->bodyTurned = 0;
    if (motion->bodyTurned > 0) {
        float yaw = (motion->body.origin + motion->body.current) * DEG_TO_RAD;
        Vec4A position = matrix.rows.w;
        float pitch = Mat4_GetPitch((const Mat4 *)&matrix);
        float roll = Mat4_GetRoll(&matrix);
        Vfpu_Mat4Identity(&matrix);
        sceVfpuMatrix4RotZ(&matrix, &matrix, roll);
        sceVfpuMatrix4RotX(&matrix, &matrix, pitch);
        sceVfpuMatrix4RotY(&matrix, &matrix, yaw);
        Vfpu_Mat4Scale(&matrix, &matrix, 0.01f);
        matrix.rows.w = position;
        Model_SetBoneWorldMatrix(motion->model, bone, &matrix);
        if (motion->charaId == CHARA_JULIUS)
            Model_RebuildBonesPruned(motion->model, boneId, (int)g_BodySkipBonesJulius, 6);
        else
            Model_RebuildBonesPruned(motion->model, boneId, (int)g_BodySkipBones, 1);
    }
}
