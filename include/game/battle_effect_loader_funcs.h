#ifndef GAME_BATTLE_EFFECT_LOADER_FUNCS_H
#define GAME_BATTLE_EFFECT_LOADER_FUNCS_H

typedef struct BattleEffectLoader BattleEffectLoader;

#ifdef __cplusplus
extern "C" {
#endif
short BattleEffectLoader_FindHouguFieldId(int unused, int slot);
int BattleEffectLoader_GetBaseFieldSlot(void *sArg);
int BattleEffectLoader_GetField(void *p0Arg, int p1, int arg2);
unsigned int BattleEffectLoader_GetFieldId(BattleEffectLoader *loader);
int BattleEffectLoader_GetFieldSlot(void *sArg);
unsigned char BattleEffectLoader_IsCommonLoaded(void *sArg);
int BattleEffectLoader_IsUnitPacksLoaded(BattleEffectLoader *loader);
int BattleEffectLoader_IsVsLoaded(int a);
void BattleEffectLoader_LoadHouguFields(void *s);
void BattleEffectLoader_ReleaseField(void *p0Arg);
void BattleEffectLoader_ReleaseHouguFields(BattleEffectLoader *loader);
void BattleEffectLoader_ReleaseVs(BattleEffectLoader *loader);
void BattleEffectLoader_ReopenPacks(BattleEffectLoader *loader);
void BattleEffectLoader_RequestCommon(BattleEffectLoader *loader);
void BattleEffectLoader_RequestField(void *p0Arg, int map, int arg2);
void BattleEffectLoader_RequestHouguFields(void *loader);
void BattleEffectLoader_RestoreFieldBloom(BattleEffectLoader *loader, int slot, int unused);
void BattleEffectLoader_SetBaseFieldSlot(void *sArg, int x, int arg2);
void BattleEffectLoader_SetFieldSlot(void *sArg, int x, int arg2);
void BattleEffectLoader_SetHouguFieldIds(BattleEffectLoader *loader, int *ids, unsigned int count, int unused);
void BattleEffectLoader_StartLoad(BattleEffectLoader *loader);
void BattleEffectLoader_UpdateUnitPacks(BattleEffectLoader *loader);
#ifdef __cplusplus
}
#endif

#endif
