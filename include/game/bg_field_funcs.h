#ifndef GAME_BG_FIELD_FUNCS_H
#define GAME_BG_FIELD_FUNCS_H

#include "game/addr.h"
#include "game/bool.h"

typedef struct FieldObj FieldObj;
typedef struct Actor Actor;
typedef struct BgField BgField;
typedef struct BgLight BgLight;
typedef struct BgFieldView BgFieldView;
typedef struct FieldMapPack FieldMapPack;
typedef struct Vec3 Vec3;
typedef struct Vec3WA Vec3WA;

#ifdef __cplusplus
extern "C" {
#endif
void BgField_AddAreaShapes(BgField *bgField);
Addr BgField_AnimPartsBegin(BgField *bgField);
Addr BgField_AnimPartsEnd(BgField *bgField);
void BgField_ApplyCurrentFog(void);
void BgField_ApplyCurrentParam(int id);
void BgField_ApplyFog(BgField *bgField);
void BgField_ApplyParam(BgField *bgField, int id);
void BgField_ChangeModelMotion(BgField *bgField, int index, Addr motionId);
void BgField_ChangeModelTexAnim(BgField *bgField, int index, UAddr texAnimId);
unsigned int BgField_CheckCurrentWalkable(const void *pos);
void BgField_CheckTraps(Addr actor);
void BgField_CheckTrapsAt(BgField *bgField, Actor *actor, float cellSize);
int BgField_CheckWalkable(BgField *bgField, Vec3 *pos, float radius);
void BgField_ClearPartFades(BgField *bgField);
void BgField_ClearParts(BgFieldView *bgField);
void BgField_Close(void);
void BgField_CollectParts(BgField *bgField, Vec3WA *pos, float cellSize);
void BgField_Create(void);
void *BgField_Ctor(BgField *bgField);
void BgField_DeleteGroundEffect(BgField *bgField);
void BgField_Destroy(void);
void BgField_DestroyInstance(void);
void BgField_Draw(BgField *bgField);
void BgField_DrawAnimatedPartList(BgField *bgField, Addr arg1, float arg2);
void BgField_DrawAnimatedParts(int arg0);
void BgField_DrawAnimatedPass(BgField *bgField);
void BgField_DrawBlobShadows(void);
void BgField_DrawCurrent(void);
void BgField_DrawCurrentAnimated(Addr arg);
void BgField_DrawCurrentFaded(Addr arg);
void BgField_DrawCurrentFrontModels(void);
void BgField_DrawDungeon(BgField *bgField);
void BgField_DrawFadedPartList(BgField *bgField, Addr arg1, float arg2);
void BgField_DrawFadedParts(int arg0);
void BgField_DrawFadedPass(BgField *bgField);
void BgField_DrawFrontModels(BgField *bgField);
void BgField_DrawModels(BgField *bgField);
void BgField_DrawOpaquePartList(BgField *bgField, void *arg1);
void BgField_DrawOpaquePass(BgField *bgField);
void BgField_Dtor(void *bgField, int flags);
Addr BgField_Get(void);
int BgField_GetBaseAmbient(void);
Addr BgField_GetCollision(void);
void *BgField_GetCollisionList(void);
Addr BgField_GetCurrentModel(int index);
Addr BgField_GetDesign(void);
void *BgField_GetFog(void);
int BgField_GetId(void);
BgLight *BgField_GetLight(void);
Addr BgField_GetLightBox(void);
Addr BgField_GetMap(void);
Addr BgField_GetModel(void *bgField, int index);
Addr BgField_GetModels(void);
Addr BgField_GetNavigation(void);
void *BgField_GetPoisonRate(void);
Addr BgField_GetShadowCollision(void);
Addr BgField_GetShadowSeen(void);
void *BgField_GetWave(void);
unsigned int BgField_HasAnimPart(Addr bgField, Addr part);
int BgField_HasPart(BgField *bgField, void *part);
void BgField_HideModel(BgField *bgField, int index);
void BgField_InitParts(BgField *bgField);
int BgField_IsCurrentServantName(void);
int BgField_IsDrawStep(void);
int BgField_IsDungeon(BgField *bgField);
int BgField_IsHidden(BgField *bgField);
int BgField_IsMapPakReady(Addr a);
int BgField_IsSubMapPakReady(Addr a);
void BgField_Load(BgFieldView *bgField, int id);
void BgField_LoadCurrentFld(FieldObj *fieldObj, int modelId);
void BgField_LoadParts(BgField *bgField, const char *dir, int arg2);
void BgField_LoadTextures(Addr a, int areaId);
void BgField_Open(int areaId);
Addr BgField_PartsBegin(BgField *bgField);
Addr BgField_PartsEnd(BgField *bgField);
void BgField_ReleaseMapPak(void);
void BgField_ReleaseResources(int *bgField);
void BgField_ReleaseSubMapPak(FieldMapPack *fieldMapPack);
void BgField_RequestMapPak(int areaId);
void BgField_RequestSubMapPak(FieldMapPack *fieldMapPack, int areaId, int a, int b);
void BgField_ReserveParts(Addr bgField);
void BgField_ResetState(void *bgField);
void BgField_RunAnimatedPass(void);
void BgField_RunFadedPass(void);
void BgField_RunOpaquePass(void);
void BgField_SetCurrentModelLoop(int index, unsigned char loop);
void BgField_SetCurrentModelFlags(int index, int flags);
void BgField_SetCurrentModelFrame(int index, int frame);
void BgField_SetCurrentModelScroll(int index, float speed);
void BgField_SetCurrentShapeVisible(int index, Addr name, unsigned char visible);
void BgField_SetLightBox(int lightBox);
void BgField_SetModelLoop(Addr bgField, int index, unsigned char loop);
void BgField_SetModelFlags(BgField *bgField, int index, int flags);
void BgField_SetModelFrame(BgField *bgField, int index, int frame);
void BgField_SetModelScroll(float speed, Addr bgField, int index);
void BgField_SetModelsColor(BgField *bgField, int color);
void BgField_SetShapeVisible(Addr bgField, int index, UAddr name, unsigned char visible);
void BgField_SetTrapEnterSub(BgField *bgField, int sub);
void BgField_SetTrapLeaveSub(BgField *bgField, int sub);
void BgField_SetTrapsEnabled(BgField *bgField, int enabled);
void BgField_SetVisible(BgField *bgField, int visible);
void BgField_ShowModel(BgField *bgField, int index);
void BgField_SpawnGroundEffect(BgField *bgField);
void BgField_StartBrighten(BgField *bgField, int duration);
void BgField_StartCurrentModelFade(int index, int duration, float start, float end);
void BgField_StartCurrentPaletteAnim(int index, Addr texName, int row, int start, int backwards, int count, float speed);
void BgField_StartCurrentPaletteFade(int from, int to, int duration);
void BgField_StartDarken(BgField *bgField, int duration);
void BgField_StartModelFade(BgField *bgField, int index, int duration, float start, float end);
void BgField_StartPaletteAnim(BgField *bgField, int index, Addr texName, int row, int start, int backwards, int count, float speed);
void BgField_StartPaletteFade(BgField *bgField, int from, int to, int duration);
void BgField_Unload(void *bgField);
void BgField_Update(BgField *bgField);
void BgField_UpdateColorFade(BgField *bgField);
void BgField_UpdateCurrent(void);
void BgField_UpdateCurrentVisibility(void *pos);
void BgField_UpdateDungeonModels(BgField *bgField);
void BgField_UpdateModels(BgField *bgField);
void BgField_UpdatePaletteFade(BgField *bgField);
void BgField_UpdatePartCollisions(Addr bgField);
void BgField_UpdatePartFades(BgField *bgField, Vec3WA *pos, float cellSize);
#ifdef __cplusplus
bool BgField_CreateInstance(void);
void BgField_PlayAllModels(BgField *bgField, bool paused);
void BgField_PlayAllCurrentModels(bool paused);
void BgField_PlayCurrentModel(int index, bool paused);
void BgField_SetCurrentModelsLoop(bool loop);
void BgField_PlayModel(BgField *bgField, int index, bool paused);
void BgField_SetModelsLoop(BgField *bgField, bool loop);
}
#endif

#endif
