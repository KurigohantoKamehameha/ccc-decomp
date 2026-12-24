#ifndef GAME_FIELD_OBJ_FUNCS_H
#define GAME_FIELD_OBJ_FUNCS_H

struct Actor;
struct FieldObj;
struct Obj8E0;
struct Pos3W;
struct Vec3W;
struct Vec3WA;

extern "C" {
void FieldObj_AttachToActor(int p0, int p1, int p2, int p3);
void FieldObj_ClearFlagsByName(int arg0, int arg1);
void FieldObj_CollideActor(Actor *a);
void FieldObj_CollideActors(void);
void FieldObj_CollidePairs(void);
int FieldObj_CountByFlags(int m1, int m2);
void FieldObj_DarkenAll(void);
void FieldObj_Delete(FieldObj *fieldObj);
void FieldObj_DeleteAll(void);
void FieldObj_DeleteByFlags(int arg0);
int FieldObj_DestroyScripts(void);
void FieldObj_DetachFromActor(int *arg0, int arg1);
void FieldObj_Draw(FieldObj *fieldObj);
void FieldObj_DrawFirst(void);
void FieldObj_DrawLast(void);
void FieldObj_DrawNormal(void);
FieldObj *FieldObj_FindByFlags(unsigned int mask, int id);
FieldObj *FieldObj_FindById(int id);
FieldObj *FieldObj_FindByName(const char *name, int id);
FieldObj *FieldObj_FindNearest(Vec3WA *pos, int mask, int excl, float *dist);
int FieldObj_FindScriptEntry(int unused, const char *name, int *outSlot, int *outIndex);
void FieldObj_HitActor(FieldObj *fieldObj, Actor *a);
int FieldObj_InitLists(void);
void FieldObj_InitStatic(void);
void FieldObj_IsBarrier(FieldObj *fieldObj);
int FieldObj_IsCheckpoint(int p0);
int FieldObj_IsDoor(int arg0);
int FieldObj_IsEnabledId(int id);
int FieldObj_IsEnemyFlag(int arg0);
int FieldObj_IsEnemyFlagObj(FieldObj *fieldObj);
int FieldObj_IsMinimapIcon(FieldObj *fieldObj);
int FieldObj_IsRareTreasure(int arg0);
int FieldObj_IsRecovery(int p0);
int FieldObj_IsReliefId(int id);
int FieldObj_IsShinjiWallOrRoadblock(int id);
int FieldObj_IsStairs(int p0);
int FieldObj_IsSwitch(int arg0);
int FieldObj_IsTouching(FieldObj *fieldObj, FieldObj *fieldObj2);
int FieldObj_IsTrap(FieldObj *fieldObj);
int FieldObj_IsTreasure(int arg0);
int FieldObj_IsWall(int arg0);
void FieldObj_LoadScript(const char *path, int i);
Obj8E0 *FieldObj_New(Obj8E0 *a0, int a1, int a2, Vec3W *a3, Vec3W *t0, Vec3W *t1, int t2, int t3);
void FieldObj_PopDrawFlags(void);
void FieldObj_PushDrawFlags(int arg0);
int FieldObj_RayCast(Pos3W *a, Pos3W *b, Pos3W *c, Pos3W *d);
void FieldObj_RestoreColorAll(void);
void FieldObj_SetCheckpointActive(int id, int on);
void FieldObj_SetDisabled(const char *name, int id, int on);
void FieldObj_SetDoor(int id, int on);
void FieldObj_SetFlagsByName(int arg0, int arg1);
void FieldObj_SetHidden(int a, int b, int hide);
void FieldObj_SetHiddenById(int id, int on);
void FieldObj_SetModelColor(FieldObj *fieldObj, int v);
void FieldObj_SetRadiusByName(const char *name, float v);
void FieldObj_SetSwitch(int id, int on);
void FieldObj_SetTakenFlag(FieldObj *fieldObj);
void FieldObj_StartDarken(FieldObj *fieldObj, int a);
void FieldObj_StartMove(FieldObj *fieldObj, Vec3W *v, int x);
void FieldObj_StartRestoreColor(FieldObj *fieldObj, int a);
void FieldObj_ToggleChocolate(int id, int on);
void FieldObj_ToggleJinakoDoor(int n0, int zz22);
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
}

#endif
