#ifndef GAME_FIELD_FUNCS_H
#define GAME_FIELD_FUNCS_H

#include "game/addr.h"

typedef struct FieldObj FieldObj;
typedef struct Actor Actor;
typedef struct BattleParam BattleParam;
typedef struct BgField BgField;
typedef struct FieldMapPack FieldMapPack;
typedef struct FieldView FieldView;
typedef struct Script Script;

#ifdef __cplusplus
extern "C" {
#endif
void Field_ChangeArea(int areaId);
void Field_ClearFade(void);
void Field_ClearFlag(int flag);
void Field_CopyScript(Script *script);
void Field_Destroy(void);
int Field_EscapedLastBattle(void);
void Field_Exit(void);
int Field_FindParam(int id, FieldView *out);
int Field_FindPoint(Addr name);
Addr Field_Get(void);
BattleParam Field_GetBattleParam(void);
int Field_GetEnemyKind(void);
int Field_GetFlags(void);
Addr Field_GetInfo(void);
Addr Field_GetPoint(int index, Addr out);
Script *Field_GetScript(void);
int Field_GetScriptFlag(void);
unsigned char Field_GetSkipNext(void);
int Field_HasFlag(int flag);
int Field_HasNoFade(void);
void Field_HideObjective(void);
int Field_IsActive(void);
int Field_IsLevelPakReady(void);
int Field_IsMapPakReady(void);
int Field_IsResidentPakReady(void);
unsigned char Field_IsServantName(void *bgField);
int Field_IsSubMapPakReady(void);
void Field_LoadFld(BgField *bgField, FieldObj *fieldObj, int modelId);
void Field_LoadLevelData(void);
int Field_LoadLists(void);
void Field_LoadMapTextures(int areaId);
int Field_LoadParamList(void);
void Field_LoadResident(void);
int Field_LoadTexture(int id, Addr name);
void Field_MakeSubMapPakName(FieldMapPack *fieldMapPack, int areaId, char *out, int a, int costume);
void Field_PlayEncounterEffect(Actor *actor, Actor *actor2);
void Field_PlayEncounterEffectStub(void *arg0, int arg1);
void Field_RecordPerfectBattle(void *param);
void Field_ReleaseLevel(void);
void Field_ReleaseLevelData(void);
void Field_ReleaseLevelIfChanged(void);
void Field_ReleaseLevelPak(void);
void Field_ReleaseLists(void);
void Field_ReleaseMapPak(void *bgField);
void Field_ReleaseMapResources(void);
void Field_ReleaseParamList(void);
void Field_ReleaseResident(void);
void Field_ReleaseResidentData(void);
void Field_ReleaseResidentIfChanged(void);
void Field_ReleaseResidentPak(void);
void Field_ReleaseSubMapPak(void);
void Field_RequestArea(int areaId, int entryPoint);
int Field_RequestLevelPak(int areaId);
void Field_RequestMapPak(void *t, int areaId);
int Field_RequestResidentPak(int areaId);
void Field_RequestSubMapPak(int areaId, int p1, int p2);
void Field_ResetSceneFlags(void);
int Field_RunScript(int scriptId);
void Field_SetArea(int areaId);
void Field_SetBattleParam(BattleParam *battleParam);
void Field_SetEnabled(unsigned char enabled, int skip);
void Field_SetFlag(int flag);
void Field_SetPointNames(Addr names);
void Field_SetPointTable(int table);
void Field_SetScriptFlag(unsigned char flag);
void Field_SetScriptTable(int table);
void Field_SetSkipNext(unsigned char skip);
void Field_ShowObjective(void);
void Field_ShowObjectiveBriefly(void);
void Field_StartBattle(Addr player, Addr enemy, int p2, int p3, float angle);
void Field_StartFadeIn(void);
void Field_Unload(void);
int Field_UpdateFade(void);
void Field_UpdateObjectiveTimer(void);
#ifdef __cplusplus
}
#endif

#endif
