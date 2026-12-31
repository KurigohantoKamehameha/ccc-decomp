#ifndef GAME_ACTOR_FUNCS_H
#define GAME_ACTOR_FUNCS_H

#include "game/bool.h"
#include "game/actor.h"
#include "game/color.h"
#include "game/mat4_axes.h"

typedef void AnyVec3;
typedef struct Action Action;
typedef struct Mat4 Mat4;
typedef void AnyMat4;

#ifdef __cplusplus
extern "C" {
#endif

void ActorMgr_ApplyHiddenRequest(void);
void ActorMgr_BeginShadows(void *arg);
void ActorMgr_ClearEventMotions(void);
void ActorMgr_ClearFlags(int group, int field, unsigned int mask);
void ActorMgr_ClearHiddenRequests(void);
void ActorMgr_ClearInvisible(void);
void ActorMgr_CollideActors(void);
void ActorMgr_CollideFieldObjs(void);
int ActorMgr_Count(int group);
int ActorMgr_CountByName(const char *name);
int ActorMgr_CountEnemies(void);
void ActorMgr_DeleteStepEffects(void);
void ActorMgr_DestroyActors(void);
void ActorMgr_DisableLookAt(int disable);
void ActorMgr_DrawBlobShadows(void);
void ActorMgr_EndShadows(void *arg);
void ActorMgr_ExpireTimers(void);
void ActorMgr_InitGlobal(void);
void ActorMgr_Link(Actor *actor);
void ActorMgr_MakeGray(void);
void ActorMgr_MakeSepia(void);
void ActorMgr_ReleaseActors(void);
void ActorMgr_Remove(Actor *actor);
void ActorMgr_RequestHidden(Actor *actor, int hidden, int othersOnly);
void ActorMgr_ResetLookAt(void);
void ActorMgr_SetFlags(int group, int field, unsigned int mask);
void ActorMgr_SetNoCollideEnemies(int noCollide);
void ActorMgr_SetNoCollideOthers(Actor *actor, int mode, int noCollide);
void ActorMgr_SyncLookAt(void);
void ActorMgr_Unlink(Actor *actor);
void ActorMgr_UpdateReactions(void);

Actor *Actor_Ctor(Actor *actor);
void Actor_Dtor(Actor *actor, unsigned int mode);
void Actor_Reset(Actor *actor);
void Actor_Update(Actor *actor);
void Actor_Draw(Actor *actor);

Actor *Actor_FindByExactName(const char *name);
Actor *Actor_FindById(int id);
Actor *Actor_FindByIdVariant(int id, int modelVariant, int variant);
Actor *Actor_FindByKind(int kind);
Actor *Actor_FindByLeader(Actor *leader);
Actor *Actor_FindByMotionPath(const char *path);
Actor *Actor_FindByName(const char *name);
Actor *Actor_FindByNameOrId(const char *name);
Actor *Actor_FindNearestByLevel(Actor *actor, float *distance, int level, const char *exceptName);
Actor *Actor_FindNearestTarget(Actor *actor, float range, int unused);
Actor *Actor_FindTargetableByName(const char *name);
Actor *Actor_GetAt(unsigned int index);
Actor *Actor_GetPartnerOrLeader(Actor *actor);
void Actor_MakePartner(const char *name);
void Actor_ShowByName(const char *name, int show);

#ifdef CCC_PORT
void Actor_GetWorldMatrix(Mat4 *out, Actor *actor);
void Actor_GetHeadMatrix(Mat4 *out, Actor *actor);
void Actor_GetBodyMatrix(Mat4 *out, Actor *actor);
#else
Mat4 Actor_GetWorldMatrix(Actor *actor);
Mat4 Actor_GetHeadMatrix(Actor *actor);
Mat4 Actor_GetBodyMatrix(Actor *actor);
#endif
AnyVec3 *Actor_GetPos(Actor *actor, AnyVec3 *out);
Vec3WA *Actor_BackupPos(Actor *actor);
void Actor_SetPos(Actor *actor, float x, float y, float z);
void Actor_SetPosVec(Actor *actor, const AnyVec3 *position);
void Actor_FollowFieldPath(Actor *actor, const char *pointName, float speed, int flags);
AnyVec3 *Actor_ResolvePosition(Actor *actor, int kind, AnyVec3 *out, float x, float y, float z);
float Actor_GetYaw(Actor *actor);
AnyVec3 *Actor_GetRotation(Actor *actor);
void Actor_SetRotY(Actor *actor, float yaw);
void Actor_SetRotation(Actor *actor, const AnyVec3 *rotation);
void Actor_SetRotationVec(Actor *actor, const AnyVec3 *rotation);
void Actor_SetScale(Actor *actor, float scale);
void Actor_SetDrawDistance(Actor *actor, float distance);
void Actor_UpdateWorldMatrix(Actor *actor);
int Actor_GetBoneMatrix(Actor *actor, int boneId, AnyMat4 *out);
void Actor_GetHeadPos(Actor *actor, AnyVec3 *out);
void Actor_SwapWithPartner(const AnyVec3 *source, const AnyVec3 *target, Actor *actor);

void Actor_SetSpeed(Actor *actor, float speed);
void Actor_SetSpeedFixed(Actor *actor, int speed);
int Actor_GetFieldSpeed(Actor *actor);
void Actor_MoveTo(Actor *actor, const AnyVec3 *target, float speed);
int Actor_IsMoveDone(Actor *actor);
void Actor_HaltMove(Actor *actor);
int Actor_TurnToDeg(Actor *actor, float yaw, float speed);
int Actor_TurnToRad(Actor *actor, float yaw, float speed);
int Actor_TurnTowardPosition(Actor *actor, const AnyVec3 *target, float speed);
float Actor_ResolveTurnAngle(Actor *actor, int mode, float angle);
float Actor_GetStickTurn(Actor *actor, int *moved);
void Actor_ClearButtons(Actor *actor);
void Actor_UpdateButtons(Actor *actor);
void Actor_UpdateMovement(Actor *actor);
void Actor_UpdateSteering(Actor *actor);
void Actor_UpdateGround(Actor *actor);

void Actor_SetPath(Actor *actor, const char *name);
void Actor_FollowPath(Actor *actor);
int Actor_IsOnPath(Actor *actor);
float Actor_GetPathDistance(Actor *actor, float radius);
void Actor_UpdatePathFollow(Actor *actor);
int Actor_IsFollowDone(Actor *actor);
void Actor_ClearFollow(Actor *actor);

int Actor_ApplyAction(Actor *actor);
int Actor_ChooseAction(Actor *actor);
int Actor_GetForcedAction(Actor *actor);
int Actor_GetMoveAction(Actor *actor);
int Actor_GetReactionAction(Actor *actor);
int Actor_GetRuleAction(Actor *actor);
int Actor_MatchRules(Actor *actor, ActorRule *rules);
void Actor_SetAction(Actor *actor, int action, int spendMp);
void Actor_UpdateBusyState(Actor *actor);
void Actor_UpdateScript(Actor *actor);
void Actor_SetScriptEntry(Actor *actor, int entry);

void Actor_InitAiScript(Actor *actor);
void Actor_ResetAi(Actor *actor);
void Actor_ResetAiDash(Actor *actor);
void Actor_ResetAiPause(Actor *actor);
void Actor_ResetAiScript(Actor *actor, const int *offsets);
void Actor_RestartAiCycle(Actor *actor);
void Actor_RunAiScript(Actor *actor, int *program, int hold);
int Actor_CheckAiCondition(Actor *actor, int condition, int value);
void Actor_SetAiState(Actor *actor, int state);
void Actor_SetAiSubState(Actor *actor, int subState);
void Actor_UpdateAi(Actor *actor);
void Actor_UpdateAiStub(Actor *actor);
int Actor_IsTargetInView(Actor *actor, float fov);
int Actor_IsTargetable(Actor *actor, int ignoreAttack);
int Actor_IsWithinFacingArc(Actor *actor, float arc);

int Actor_CanPaySkillCost(Actor *actor, int *cost);
int Actor_CheckMasterMpHalf(Actor *actor);
int Actor_ApplyHpMpEffect(Actor *actor, int kind, int amount, int parameter);
int Actor_GetHpMpChange(Actor *actor, int kind, int parameter, int amount, int current, int maximum);
int Actor_CompareLevel(Actor *actor, Actor *other);
int Actor_StartAutoBattle(Actor *actor);
void Actor_UpdateAutoBattle(Actor *actor);
void Actor_UpdateRespawn(Actor *actor);
void Actor_TickCooldown(Actor *actor);
int Actor_HasHitId(Actor *actor, int hitId);
void Actor_AddHitId(Actor *actor, int hitId);
int Actor_RollPartnerGuard(Actor *actor);
void Actor_EnterTriggerZone(Actor *actor);
void Actor_UpdateTriggerZone(Actor *actor, int force);
void Actor_ResetPlayerTriggerZone(void);
int Actor_GetCollisionNode(Actor *actor);
void Actor_SetNoCollideByName(const char *name, int noCollide);
void Actor_SetShapeEnabled(Actor *actor, int enabled);

void Actor_PlayMotion(Actor *actor, int motion, int mode, float frame);
void Actor_PlayMotionOf(Actor *actor, Actor *source, int motion, int mode, float frame);
void Actor_SetMotionBlend(Actor *actor, float blend);
void Actor_UpdateAnimPaks(Actor *actor);
void Actor_PlayActionSe(Actor *actor, int type);
void Actor_PlayFootstep(Actor *actor, int stepped);
void Actor_UpdateFootsteps(Actor *actor, int inAir);
void Actor_SpawnFootprints(Actor *actor, int inAir, unsigned char stepped);
void Actor_SpawnStepEffect(Actor *actor, Mat4Axes *matrix);
void Actor_PruneStepEffects(Actor *actor);
void Actor_DeleteStepEffects(Actor *actor);
void Actor_AttachDefaultEffect(Actor *actor, int id, int variant);
void Actor_DeleteEffect(Actor *actor);

void Actor_StartFade(Actor *actor, int state, int color, int length);
void Actor_StartFadeFrom(Actor *actor, int state, int from, int to, int length);
void Actor_UpdateFade(Actor *actor);
void Actor_UpdatePartFades(Actor *actor);
void Actor_FreePartFades(Actor *actor);
float Actor_GetFadeRate(Actor *actor);
void Actor_ClearInvisible(Actor *actor);
void Actor_Reappear(Actor *actor);
void Actor_SpawnReappearEffect(Actor *actor);
void Actor_StartTint(Actor *actor, int mode, int from, int to, int length);
void Actor_UpdateTint(Actor *actor);
void Actor_UpdateLightTint(Actor *actor);
void Actor_StartOverlay(Actor *actor, int length, int mode, int from, int to);
void Actor_ApplyOverlay(Actor *actor);
void Actor_UpdateOverlay(Actor *actor);
void Actor_EndOverlay(Actor *actor);
void Actor_MakeGray(Actor *actor);
void Actor_MakeSepia(Actor *actor);
void Actor_DrawShadow(Actor *actor);
void Actor_DrawBlobShadow(Actor *actor, int setState, float y);

int Actor_GetVariant(Actor *actor);
int Actor_GetModelVariant(Actor *actor);
void Actor_InitCostume(Actor *actor, int mode, int ankle, int part1, int part2, int glassColor, int legColor, int accessory, int accessoryArg);
int Actor_HasOtherCostume(Actor *actor);
int Actor_GetCostumePart0(Actor *actor);
int Actor_GetFemaleCostumePart1(Actor *actor);
int Actor_GetMaleCostumePart1(Actor *actor);
int Actor_GetCostumePart2(Actor *actor);
void Actor_SetCostumeTextures(Actor *actor, int current, int part1);
void Actor_SetCostumeTextures3(Actor *actor, int current, int part1, int part2);
void Actor_ApplyCostumeTextures(Actor *actor);
void Actor_FreeCostumePalettes(Actor *actor, int mode);
int Actor_ApplyGlassColor(int colorId, Actor *actor);
unsigned char Actor_ApplyLegColor(int colorId, Actor *actor);
int Actor_GetGlassColorId(Actor *actor);
int Actor_GetLegColorId(Actor *actor);
void Actor_SetColorIds(Actor *actor, int glassColorId, int legColorId);
void Actor_SetGlassColor(Actor *actor, const Rgba *colors, int count);
void Actor_SetHandColor(Actor *actor, const Rgba *colors, int count);
void Actor_SetLegColor(Actor *actor, const Rgba *colors, int count);
void Actor_SetPantsColor(Actor *actor, const Rgba *colors, int count);
int Actor_GetAccessoryFlags(Actor *actor);
void Actor_SetAccessoryFlags(Actor *actor, int flags, int arg);
int Actor_HasAccessory(Actor *actor);
int Actor_SelectAnkle(Actor *actor, int ankle);

void Actor_SelectFace(Actor *actor, int face);
void Actor_SetEyeTexture(Actor *actor, int texture);
void Actor_SetMouthTexture(Actor *actor, int texture);
void Actor_SetBlinkMode(Actor *actor, int mode);
void Actor_SetHair(Actor *actor, unsigned int hair, int show);
void Actor_SetHands(Actor *actor, int side, int shape, unsigned char hide);
void Actor_SetHiShape(Actor *actor, int shown);
void Actor_ShowCheek(Actor *actor, int show);
void Actor_ShowGlasses(Actor *actor, int show);
void Actor_ShowShape(Actor *actor, const char *name, int show);
void Actor_ShowWeapon(Actor *actor, int weapon, int show);
void Actor_UpdateFace(Actor *actor);
void Actor_UpdateBlink(Actor *actor);
void Actor_BlinkBone(Actor *actor);
void Actor_BlinkShape(Actor *actor);
void Actor_BlinkTexture(Actor *actor);
void Actor_UpdateHiShape(Actor *actor, int shown);
void Actor_UpdateFaceTextures(Actor *actor);

void Actor_InitLookAt(Actor *actor);
void Actor_InitLookAtNpc(Actor *actor, int mode);
void Actor_ResetLookAt(Actor *actor);
void Actor_ReleaseLookAt(Actor *actor);
void Actor_ReleaseLookAtNpc(Actor *actor);
void Actor_SuspendLookAt(Actor *actor);
void Actor_ResumeLookAt(Actor *actor);
void Actor_SyncLookAt(Actor *actor);
void Actor_LookAtActor(Actor *actor, const AnyVec3 *position, int actorId);
void Actor_LookAtPoint(Actor *actor, float x, float y, float z);
void Actor_StartLookAtActor(Actor *actor, const AnyVec3 *position, int actorId);
void Actor_StartLookAtMode(Actor *actor, int mode);
void Actor_SetLookAtAngles(Actor *actor, int time, int mode, float x, float y, float z);
void Actor_SetLookAtHold(Actor *actor);
void Actor_ClearLookAtHold(Actor *actor);
void Actor_SetLookAtMode(Actor *actor, int mode);
void Actor_SetLookAtRange(Actor *actor, float range);
int Actor_IsLookAtDone(Actor *actor);
void Actor_EnableLookAt(Actor *actor);
void Actor_EnableLookBody(Actor *actor);
void Actor_EnableLookPitch(Actor *actor);
void Actor_EnableLookYaw(Actor *actor);
void Actor_DisableLookAt(Actor *actor);
void Actor_DisableLookBody(Actor *actor);
void Actor_DisableLookPitch(Actor *actor);
void Actor_DisableLookYaw(Actor *actor);
void Actor_CreateLookPose(Actor *actor);
void Actor_DeleteLookPose(Actor *actor);
void Actor_UpdateLookPose(Actor *actor, unsigned char force);
void Actor_ClearRotationList(Actor *actor);
void Actor_ApplyFieldEffect(Action *action);

#ifdef __cplusplus
}

#if defined(CCC_PORT) && defined(__cplusplus) && !defined(PORT_C_FILE)
// On the PSP a returned struct is an output pointer. Other machines pass the two in different ways.
inline Mat4 Actor_GetWorldMatrix(Actor *actor)
{
    Mat4 matrix;
    Actor_GetWorldMatrix(&matrix, actor);
    return matrix;
}

inline Mat4 Actor_GetHeadMatrix(Actor *actor)
{
    Mat4 matrix;
    Actor_GetHeadMatrix(&matrix, actor);
    return matrix;
}

inline Mat4 Actor_GetBodyMatrix(Actor *actor)
{
    Mat4 matrix;
    Actor_GetBodyMatrix(&matrix, actor);
    return matrix;
}
#endif
#endif

#endif
