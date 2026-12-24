#ifndef GAME_LOOK_AT_FUNCS_H
#define GAME_LOOK_AT_FUNCS_H

typedef struct Actor Actor;
typedef struct ActorMotion ActorMotion;
typedef struct Bone Bone;
typedef struct Model Model;
typedef struct Pos3W Pos3W;
typedef struct Vec3 Vec3;
typedef struct Vec3W Vec3W;
typedef struct Vec3WA Vec3WA;
typedef struct Vec4 Vec4;

#ifdef __cplusplus
extern "C" {
#endif
void LookAt_ApplyBody(Bone *bone);
void LookAt_ApplyBones(ActorMotion *motion, Model *model);
void LookAt_ApplyHead(ActorMotion *motion);
void LookAt_ApplyPendingSync(ActorMotion *motion);
void LookAt_ClearHold(ActorMotion *motion);
void LookAt_ClearPendingFlag1(ActorMotion *actorMotion);
void LookAt_ClearTurning(ActorMotion *motion);
ActorMotion *LookAt_Ctor(ActorMotion *motion);
void LookAt_Disable(ActorMotion *motion);
void LookAt_DisableBody(ActorMotion *motion);
void LookAt_DisablePitch(ActorMotion *motion);
void LookAt_DisableYaw(ActorMotion *motion);
void LookAt_Dtor(ActorMotion *motion, int f);
void LookAt_Enable(ActorMotion *motion);
void LookAt_EnableBody(ActorMotion *motion);
void LookAt_EnablePitch(ActorMotion *motion);
void LookAt_EnableYaw(ActorMotion *motion);
void LookAt_FilterTarget(Vec3 *output, const Vec3 *from, const Vec3 *to);
void LookAt_GetAngle(int mode, const Vec3 *a, const Vec3 *b, const void *unused, float *out);
float LookAt_GetMatrixYawDeg(Bone *t, int a);
void LookAt_Hold(ActorMotion *motion);
void LookAt_Init(ActorMotion *actorMotion, float f, Actor *actor, Actor *bArg, int c);
int LookAt_IsActive(ActorMotion *motion);
int LookAt_IsBodyAllowed(ActorMotion *motion);
int LookAt_IsMotionAllowed(ActorMotion *state);
int LookAt_IsTurnDone(ActorMotion *motion);
void LookAt_ReadBodyYaw(ActorMotion *motion);
void LookAt_ReadHeadPose(ActorMotion *bone, int on);
void LookAt_RefreshTarget(ActorMotion *motion, const Vec4 *position, const Vec4 *rotation);
void LookAt_Release(ActorMotion *motion);
void LookAt_Reset(ActorMotion *motion);
void LookAt_ResetTurns(ActorMotion *motion);
void LookAt_Resume(ActorMotion *motion);
void LookAt_SetActorTarget(ActorMotion *motion, int mode);
void LookAt_SetAngles(ActorMotion *actorMotion, int time, int mode, float x, float y, float z);
void LookAt_SetHold(ActorMotion *motion);
void LookAt_SetMode(ActorMotion *motion, int state);
void LookAt_SetPendingFlag1(ActorMotion *actorMotion);
void LookAt_SetPointTarget(ActorMotion *motion, Vec3W *v);
void LookAt_SetRange(ActorMotion *motion, float x0);
void LookAt_SetTurning(ActorMotion *motion);
void LookAt_SkipBonesStubA(ActorMotion *actorMotion, Model *model);
void LookAt_SkipBonesStubB(ActorMotion *actorMotion, Model *model);
void LookAt_StartActorTarget(ActorMotion *state, int mode, const Vec3W *position, const Vec3W *vector);
void LookAt_StartMode(ActorMotion *state, int mode, const Vec3W *position, const Vec3W *vector);
void LookAt_StaticInit(void);
void LookAt_StaticInitTables(void);
void LookAt_Suspend(void *p);
void LookAt_SyncBody(ActorMotion *motion);
void LookAt_SyncToPose(ActorMotion *motion);
void LookAt_Unhold(ActorMotion *motion);
void LookAt_Update(ActorMotion *motion, const Vec3WA *pos, const Vec3WA *rot, float spd);
void LookAt_UpdateBones(ActorMotion *motion, Model *model);
void LookAt_UpdateTarget(ActorMotion *motion, const Pos3W *pos, const Pos3W *rot);
void LookAt_UpdateTargetStub(ActorMotion *actorMotion);
void LookAt_UseActorMatrix(ActorMotion *actorMotion);
void LookAt_UseBoneMatrix(ActorMotion *actorMotion);
#ifdef __cplusplus
}
#endif

#endif
