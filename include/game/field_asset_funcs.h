#ifndef GAME_FIELD_ASSET_FUNCS_H
#define GAME_FIELD_ASSET_FUNCS_H

#include "game/addr.h"

typedef struct DungeonMap DungeonMap;

#ifdef __cplusplus
extern "C" {
#endif
Addr FieldAsset_AddCollision(Addr data, int arg1, void *matrix);
void FieldAsset_ApplyPropColors(DungeonMap *dungeonMap);
void FieldAsset_Clear(void);
void FieldAsset_ClearCollisions(void);
void FieldAsset_Create(int count);
void FieldAsset_CreateProps(int count);
void FieldAsset_Destroy(void);
void FieldAsset_DestroyProps(void);
Addr FieldAsset_GetCollision(int index);
Addr FieldAsset_GetModel(int index);
Addr FieldAsset_GetProp(int index);
int FieldAsset_GetPropCount(void);
void FieldAsset_InitCollisions(void);
void FieldAsset_LoadProp(Addr id, int slot, int instanceCount, int loadFlags);
void FieldAsset_RestorePropColors(void);
void FieldAsset_SetCollision(Addr collision, int index);
void FieldAsset_SetModel(Addr model, int index);
void FieldAsset_SetPropColor(int index, int texId, int row, int start, int backwards, int count, float speed);
void FieldAsset_SetPropLoop(int index, int loop);
void FieldAsset_UpdatePropColors(void);
#ifdef __cplusplus
}
#endif

#endif
