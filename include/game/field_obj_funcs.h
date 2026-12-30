#ifndef GAME_FIELD_OBJ_FUNCS_H
#define GAME_FIELD_OBJ_FUNCS_H

typedef struct Actor Actor;
typedef struct FieldObj FieldObj;
typedef struct FieldObjList FieldObjList;
typedef struct Model Model;
typedef struct Pos3W Pos3W;
typedef struct Vec3W Vec3W;
typedef struct Vec3WA Vec3WA;

#ifdef __cplusplus
extern "C" {
#endif
void FieldObj_AttachToActor(const char *name, int id, int actorId, int bone);
void FieldObj_ClearFlagsByName(const char *name, int flags);
void FieldObj_CollideActor(Actor *actor);
void FieldObj_CollideActors(void);
void FieldObj_CollidePairs(void);
int FieldObj_CountByFlags(int mask, int without);
void FieldObj_DarkenAll(void);
void FieldObj_Delete(FieldObj *fieldObj);
void FieldObj_DeleteAll(void);
void FieldObj_DeleteByFlags(int flags);
void FieldObj_DestroyScripts(void);
void FieldObj_DetachFromActor(const char *name, int id);
void FieldObj_Draw(FieldObj *fieldObj);
void FieldObj_DrawFirst(void);
void FieldObj_DrawLast(void);
void FieldObj_DrawNormal(void);
FieldObj *FieldObj_FindByFlags(unsigned int mask, int id);
FieldObj *FieldObj_FindById(int id);
FieldObj *FieldObj_FindByName(const char *name, int id);
FieldObj *FieldObj_FindNearest(Vec3WA *pos, int mask, int excl, float *dist);
int FieldObj_FindScriptEntry(int unused, const char *name, int *outSlot, int *outIndex);
void FieldObj_HitActor(FieldObj *fieldObj, Actor *actor);
int FieldObj_InitLists(void);
void FieldObj_InitStatic(void);
int FieldObj_IsActorInside(FieldObj *fieldObj, Actor *actor);
void FieldObj_DrawFirstUnlessBarrier(FieldObj *fieldObj);
int FieldObj_IsCheckpoint(FieldObj *fieldObj);
int FieldObj_IsDoor(FieldObj *fieldObj);
int FieldObj_IsEnabledId(int id);
int FieldObj_GetEnemyFlagId(FieldObj *fieldObj);
int FieldObj_IsEnemyFlagObj(FieldObj *fieldObj);
int FieldObj_IsMinimapIcon(FieldObj *fieldObj);
int FieldObj_IsRareTreasure(FieldObj *fieldObj);
int FieldObj_IsRecovery(FieldObj *fieldObj);
int FieldObj_IsReliefId(int id);
int FieldObj_IsShinjiWallOrRoadblock(int id);
int FieldObj_IsStairs(FieldObj *fieldObj);
int FieldObj_IsSwitch(FieldObj *fieldObj);
int FieldObj_IsTouching(FieldObj *fieldObj, FieldObj *fieldObj2);
int FieldObj_IsTrap(FieldObj *fieldObj);
int FieldObj_IsTreasure(FieldObj *fieldObj);
int FieldObj_IsWall(FieldObj *fieldObj);
void FieldObj_LoadScript(const char *path, int slot);
void FieldObj_MoveByName(const char *name, int id, Pos3W pos, int duration);
FieldObj *FieldObj_New(FieldObjList *list, int scriptId, int kind, const Vec3WA *position, const Vec3WA *scale,
    const Vec3WA *rotation, int flags, Model *model);
void FieldObj_PopDrawFlags(void);
void FieldObj_PushDrawFlags(int flags);
int FieldObj_RayCast(Pos3W *from, Pos3W *to, Pos3W *outHit, Pos3W *outNormal);
void FieldObj_RestoreColorAll(void);
void FieldObj_SetCheckpointActive(int id, int on);
void FieldObj_SetDisabled(const char *name, int id, int on);
void FieldObj_SetDoor(int id, int on);
void FieldObj_SetFlagsByName(const char *name, int flags);
void FieldObj_SetAnimPlaying(const char *name, int id, int playing);
void FieldObj_SetHiddenById(int id, int on);
void FieldObj_SetModelColor(FieldObj *fieldObj, int color);
void FieldObj_SetPos(FieldObj *fieldObj, Pos3W pos);
void FieldObj_SetPosByName(const char *name, int id, Pos3W pos);
void FieldObj_SetRadiusByName(const char *name, float radius);
void FieldObj_SetSwitch(int id, int on);
void FieldObj_SetTakenFlag(FieldObj *fieldObj);
void FieldObj_StartDarken(FieldObj *fieldObj, int duration);
void FieldObj_StartMove(FieldObj *fieldObj, Pos3W target, int duration);
void FieldObj_StartRestoreColor(FieldObj *fieldObj, int duration);
void FieldObj_ToggleChocolate(int id, int on);
void FieldObj_ToggleJinakoDoor(int id, int on);
void FieldObj_ToggleRaniDoor(int id, int on);
void FieldObj_ToggleShield(int id, int on);
void FieldObj_ToggleShieldLv1(int id, int on);
void FieldObj_ToggleShieldLv2(int id, int on);
void FieldObj_ToggleShieldLv3(int id, int on);
int FieldObj_Update(FieldObj *fieldObj);
void FieldObj_UpdateAll(void);
void FieldObj_UpdateFade(FieldObj *fieldObj);
void FieldObj_UpdateIfRunning(void);
void FieldObj_UpdateManual(void);
void FieldObj_UpdateMove(FieldObj *fieldObj);
void FieldObj_UpdateSinking(FieldObj *fieldObj);
#ifdef __cplusplus
}
#endif

#endif
