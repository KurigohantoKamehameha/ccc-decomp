#ifndef GAME_FIELD_ASSET_FUNCS_H
#define GAME_FIELD_ASSET_FUNCS_H

struct DungeonMap;

extern "C" {
int FieldAsset_AddCollision(int p0, int arg1, void *arg2);
void FieldAsset_ApplyPropColors(DungeonMap *dungeonMap);
void FieldAsset_Clear(int a, int b, int c, int d);
void FieldAsset_ClearCollisions(int a, int b, int c, int d);
void FieldAsset_Create(int a, int b, int c, int d);
void FieldAsset_CreateProps(int a, int b, int c, int d);
void FieldAsset_Destroy(int a, int b, int c, int d);
void FieldAsset_DestroyProps(int a, int b, int c, int d);
int FieldAsset_GetCollision(int a, int b, int c, int d);
int FieldAsset_GetModel(int a, int b, int c, int d);
int FieldAsset_GetProp(int arg0);
int FieldAsset_GetPropCount(void);
void FieldAsset_InitCollisions(int a, int b, int c, int d);
void FieldAsset_LoadProp(int a, int b, int c, int d);
void FieldAsset_RestorePropColors(void);
void FieldAsset_SetCollision(int a, int b, int c, int d);
void FieldAsset_SetModel(int a, int b, int c, int d);
void FieldAsset_SetPropColor(int p0, int p1, int p2, int p3, int p4, int p5, float x0);
void FieldAsset_SetPropLoop(int a, int b, int c, int d);
void FieldAsset_UpdatePropColors(void);
}

#endif
