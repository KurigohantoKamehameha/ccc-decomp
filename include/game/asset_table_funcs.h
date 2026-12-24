#ifndef GAME_ASSET_TABLE_FUNCS_H
#define GAME_ASSET_TABLE_FUNCS_H

#ifdef __cplusplus
extern "C" {
#endif
void AssetTable_Clear(void);
void AssetTable_Create(int param_1);
void AssetTable_Destroy(void);
int AssetTable_GetCollision(int p0);
int AssetTable_GetModel(int p0);
void AssetTable_SetCollision(int p0, int p1);
void AssetTable_SetModel(int p0, int p1);
#ifdef __cplusplus
}
#endif

#endif
