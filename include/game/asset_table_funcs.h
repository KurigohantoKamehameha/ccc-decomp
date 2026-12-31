#ifndef GAME_ASSET_TABLE_FUNCS_H
#define GAME_ASSET_TABLE_FUNCS_H

#include "game/addr.h"

#ifdef __cplusplus
extern "C" {
#endif
void AssetTable_Clear(void);
void AssetTable_Create(int count);
void AssetTable_Destroy(void);
int AssetTable_GetCollision(int index);
int AssetTable_GetModel(int index);
void AssetTable_SetCollision(Addr collision, int index);
void AssetTable_SetModel(Addr model, int index);
#ifdef __cplusplus
}
#endif

#endif
