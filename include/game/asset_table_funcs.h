#ifndef GAME_ASSET_TABLE_FUNCS_H
#define GAME_ASSET_TABLE_FUNCS_H

#ifdef __cplusplus
extern "C" {
#endif
void AssetTable_Clear(int arg0, int arg1, int arg2, int arg3);
void AssetTable_Destroy(int arg0, int arg1, int arg2, int arg3);
int AssetTable_GetCollision(int p0, int arg1, int arg2, int arg3);
int AssetTable_GetModel(int p0, int arg1, int arg2, int arg3);
void AssetTable_SetCollision(int p0, int p1, int arg2, int arg3);
void AssetTable_SetModel(int p0, int p1, int arg2, int arg3);
#ifdef __cplusplus
}
#endif

#endif
