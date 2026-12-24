#ifndef GAME_FIELD_ASSET_FUNCS_H
#define GAME_FIELD_ASSET_FUNCS_H

typedef struct DungeonMap DungeonMap;

#ifdef __cplusplus
extern "C" {
#endif
int FieldAsset_AddCollision(int p0, int arg1, void *arg2);
void FieldAsset_ApplyPropColors(DungeonMap *dungeonMap);
void FieldAsset_Clear(void);
void FieldAsset_ClearCollisions(void);
void FieldAsset_Create(int a);
void FieldAsset_CreateProps(int a);
void FieldAsset_Destroy(void);
void FieldAsset_DestroyProps(void);
int FieldAsset_GetCollision(int a);
int FieldAsset_GetModel(int a);
int FieldAsset_GetProp(int arg0);
int FieldAsset_GetPropCount(void);
void FieldAsset_InitCollisions(void);
void FieldAsset_LoadProp(int a, int b, int c, int d);
void FieldAsset_RestorePropColors(void);
void FieldAsset_SetCollision(int a, int b);
void FieldAsset_SetModel(int a, int b);
void FieldAsset_SetPropColor(int p0, int p1, int p2, int p3, int p4, int p5, float x0);
void FieldAsset_SetPropLoop(int a, int b);
void FieldAsset_UpdatePropColors(void);
#ifdef __cplusplus
}
#endif

#endif
