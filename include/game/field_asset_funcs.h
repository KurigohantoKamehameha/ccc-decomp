#ifndef GAME_FIELD_ASSET_FUNCS_H
#define GAME_FIELD_ASSET_FUNCS_H

typedef struct DungeonMap DungeonMap;

#ifdef __cplusplus
extern "C" {
#endif
int FieldAsset_AddCollision(int data, int arg1, void *matrix);
void FieldAsset_ApplyPropColors(DungeonMap *dungeonMap);
void FieldAsset_Clear(void);
void FieldAsset_ClearCollisions(void);
void FieldAsset_Create(int count);
void FieldAsset_CreateProps(int count);
void FieldAsset_Destroy(void);
void FieldAsset_DestroyProps(void);
int FieldAsset_GetCollision(int index);
int FieldAsset_GetModel(int index);
int FieldAsset_GetProp(int index);
int FieldAsset_GetPropCount(void);
void FieldAsset_InitCollisions(void);
void FieldAsset_LoadProp(int id, int slot, int instanceCount, int loadFlags);
void FieldAsset_RestorePropColors(void);
void FieldAsset_SetCollision(int index, int collision);
void FieldAsset_SetModel(int index, int model);
void FieldAsset_SetPropColor(int index, int texId, int row, int start, int backwards, int count, float speed);
void FieldAsset_SetPropLoop(int index, int loop);
void FieldAsset_UpdatePropColors(void);
#ifdef __cplusplus
}
#endif

#endif
