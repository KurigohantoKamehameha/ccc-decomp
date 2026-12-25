#ifndef GAME_FIELD_FUNCS_H
#define GAME_FIELD_FUNCS_H

typedef struct Actor Actor;
typedef struct BattleParam BattleParam;
typedef struct BgField BgField;
typedef struct FieldMapPack FieldMapPack;
typedef struct FieldView FieldView;
typedef struct Script Script;

#ifdef __cplusplus
extern "C" {
#endif
void Field_ChangeArea(int a);
void Field_ClearFade(void);
void Field_ClearFlag(int p0);
void Field_CopyScript(Script *script);
void Field_Destroy(void);
int Field_EscapedLastBattle(void);
void Field_Exit(void);
int Field_FindParam(int id, FieldView *out);
int Field_FindPoint(int arg0);
int Field_Get(void);
BattleParam Field_GetBattleParam(BattleParam *battleParam);
int Field_GetEnemyKind(void);
int Field_GetFlags(void);
int Field_GetInfo(void);
int Field_GetPoint(int arg0, int arg1);
int Field_GetScript(void);
int Field_GetScriptFlag(void);
unsigned char Field_GetSkipNext(void);
int Field_HasFlag(int p0);
int Field_HasNoFade(void);
void Field_HideObjective(void);
int Field_IsActive(void);
int Field_IsLevelPakReady(void);
int Field_IsMapPakReady(void);
int Field_IsResidentPakReady(void);
unsigned char Field_IsServantName(void *oArg);
int Field_IsSubMapPakReady(void);
void Field_LoadFld(BgField *bgField, Actor *actor, int id);
void Field_LoadLevelData(void);
int Field_LoadLists(void);
void Field_LoadMapTextures(int a);
int Field_LoadParamList(void);
void Field_LoadResident(void);
int Field_LoadTexture(int p0, int p1);
void Field_MakeSubMapPakName(FieldMapPack *fieldMapPack, int path, char *out, int a, int sel);
void Field_PlayEncounterEffect(Actor *actor, Actor *actor2);
void Field_PlayEncounterEffectStub(void *arg0, int arg1);
void Field_RecordPerfectBattle(void *p0Arg);
void Field_ReleaseLevel(void);
void Field_ReleaseLevelData(void);
void Field_ReleaseLevelIfChanged(void);
void Field_ReleaseLevelPak(void);
void Field_ReleaseLists(void);
void Field_ReleaseMapPak(void *oArg);
void Field_ReleaseMapResources(void);
void Field_ReleaseParamList(void);
void Field_ReleaseResident(void);
void Field_ReleaseResidentData(void);
void Field_ReleaseResidentIfChanged(void);
void Field_ReleaseResidentPak(void);
void Field_ReleaseSubMapPak(void);
void Field_RequestArea(int p0, int p1);
int Field_RequestLevelPak(int id);
void Field_RequestMapPak(void *t, int a);
int Field_RequestResidentPak(int id);
void Field_RequestSubMapPak(int p0, int p1, int p2);
void Field_ResetSceneFlags(void);
int Field_RunScript(int arg0);
void Field_SetArea(int arg0);
void Field_SetBattleParam(BattleParam *battleParam);
void Field_SetEnabled(unsigned char enabled, int skip);
void Field_SetFlag(int p0);
void Field_SetPointNames(int p0);
void Field_SetPointTable(int p0);
void Field_SetScriptFlag(unsigned char a);
void Field_SetScriptTable(int p0);
void Field_SetSkipNext(unsigned char x);
void Field_ShowObjective(void);
void Field_ShowObjectiveBriefly(void);
void Field_StartBattle(int p0, int p1, int p2, int p3, float x0);
void Field_StartFadeIn(void);
void Field_Unload(void);
int Field_UpdateFade(void);
void Field_UpdateObjectiveTimer(void);
#ifdef __cplusplus
}
#endif

#endif
