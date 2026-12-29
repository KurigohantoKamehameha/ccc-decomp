#ifndef GAME_LOOK_AT_FUNCS_H
#define GAME_LOOK_AT_FUNCS_H

typedef struct Actor Actor;
typedef struct ActorMotion ActorMotion;
typedef struct Mat4 Mat4;
typedef struct Model Model;
typedef struct Pos3W Pos3W;
typedef struct Vec3 Vec3;
typedef struct Vec3W Vec3W;
typedef struct Vec3WA Vec3WA;
typedef struct Vec4 Vec4;

#ifdef __cplusplus
extern "C" {
#endif
void LookAt_ApplyBody(ActorMotion *motion);
void LookAt_ApplyBones(ActorMotion *motion, Model *model);
void LookAt_ApplyHead(ActorMotion *motion);
void LookAt_ApplyPendingSync(ActorMotion *motion);
void LookAt_ClearHold(ActorMotion *motion);
void LookAt_ClearPendingFlag1(ActorMotion *motion);
void LookAt_ClearTurning(ActorMotion *motion);
ActorMotion *LookAt_Ctor(ActorMotion *motion);
void LookAt_Disable(ActorMotion *motion);
void LookAt_DisableBody(ActorMotion *motion);
void LookAt_DisablePitch(ActorMotion *motion);
void LookAt_DisableYaw(ActorMotion *motion);
void LookAt_Dtor(ActorMotion *motion, int flags);
void LookAt_Enable(ActorMotion *motion);
void LookAt_EnableBody(ActorMotion *motion);
void LookAt_EnablePitch(ActorMotion *motion);
void LookAt_EnableYaw(ActorMotion *motion);
void LookAt_FilterTarget(Vec3 *output, const Vec3 *from, const Vec3 *to);
void LookAt_GetAngle(int mode, const Vec3 *a, const Vec3 *b, const void *unused, float *out);
float LookAt_GetMatrixYawDeg(ActorMotion *motion, const Mat4 *matrix);
void LookAt_Hold(ActorMotion *motion);
void LookAt_Init(ActorMotion *motion, float range, Model *model, Actor *actor, int charaId);
int LookAt_IsActive(ActorMotion *motion);
int LookAt_IsBodyAllowed(ActorMotion *motion);
int LookAt_IsMotionAllowed(ActorMotion *motion);
int LookAt_IsTurnDone(ActorMotion *motion);
void LookAt_ReadBodyYaw(ActorMotion *motion);
void LookAt_ReadHeadPose(ActorMotion *motion, Model *model);
void LookAt_RefreshTarget(ActorMotion *motion, const Vec4 *position, const Vec4 *rotation);
void LookAt_Release(ActorMotion *motion);
void LookAt_Reset(ActorMotion *motion);
void LookAt_ResetTurns(ActorMotion *motion);
void LookAt_Resume(ActorMotion *motion);
void LookAt_SetActorTarget(ActorMotion *motion, int actorId);
void LookAt_SetAngles(ActorMotion *motion, int time, int ease, float x, float y, float z);
void LookAt_SetHold(ActorMotion *motion);
void LookAt_SetMode(ActorMotion *motion, int state);
void LookAt_SetPendingFlag1(ActorMotion *motion);
void LookAt_SetPointTarget(ActorMotion *motion, const Vec3W *point);
void LookAt_SetRange(ActorMotion *motion, float range);
void LookAt_SetTurning(ActorMotion *motion);
void LookAt_SkipBonesStubA(ActorMotion *motion, Model *model);
void LookAt_SkipBonesStubB(ActorMotion *motion, Model *model);
void LookAt_StartActorTarget(ActorMotion *motion, int actorId, const Vec3W *position, const Vec3W *rotation);
void LookAt_StartMode(ActorMotion *motion, int state, const Vec3W *position, const Vec3W *rotation);
void LookAt_StaticInit(void);
void LookAt_StaticInitTables(void);
void LookAt_Suspend(ActorMotion *motion);
void LookAt_SyncBody(ActorMotion *motion);
void LookAt_SyncToPose(ActorMotion *motion);
void LookAt_Unhold(ActorMotion *motion);
void LookAt_Update(ActorMotion *motion, const Vec3WA *pos, const Vec3WA *rot, float range);
void LookAt_UpdateBones(ActorMotion *motion, Model *model);
void LookAt_UpdateTarget(ActorMotion *motion, const Pos3W *pos, const Pos3W *rot);
void LookAt_UpdateTargetStub(ActorMotion *motion);
void LookAt_UseActorMatrix(ActorMotion *motion);
void LookAt_UseBoneMatrix(ActorMotion *motion);
#ifdef __cplusplus
}
#endif

#endif
