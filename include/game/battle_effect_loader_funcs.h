#ifndef GAME_BATTLE_EFFECT_LOADER_FUNCS_H
#define GAME_BATTLE_EFFECT_LOADER_FUNCS_H

#include "game/addr.h"

typedef struct BattleEffectLoader BattleEffectLoader;

#ifdef __cplusplus
extern "C" {
#endif
short BattleEffectLoader_FindHouguFieldId(Addr unused, int slot);
int BattleEffectLoader_GetBaseFieldSlot(BattleEffectLoader *loader);
Addr BattleEffectLoader_GetField(BattleEffectLoader *loader, Addr slot, Addr unused);
unsigned int BattleEffectLoader_GetFieldId(BattleEffectLoader *loader);
int BattleEffectLoader_GetFieldSlot(BattleEffectLoader *loader);
unsigned char BattleEffectLoader_IsCommonLoaded(BattleEffectLoader *loader);
int BattleEffectLoader_IsUnitPacksLoaded(BattleEffectLoader *loader);
int BattleEffectLoader_IsVsLoaded(Addr a);
void BattleEffectLoader_LoadHouguFields(BattleEffectLoader *loader);
void BattleEffectLoader_ReleaseField(BattleEffectLoader *loader);
void BattleEffectLoader_ReleaseHouguFields(BattleEffectLoader *loader);
void BattleEffectLoader_ReleaseVs(BattleEffectLoader *loader);
void BattleEffectLoader_ReopenPacks(BattleEffectLoader *loader);
void BattleEffectLoader_RequestCommon(BattleEffectLoader *loader);
void BattleEffectLoader_RequestField(BattleEffectLoader *loader, int map, int unused);
void BattleEffectLoader_RequestHouguFields(BattleEffectLoader *loader);
void BattleEffectLoader_RestoreFieldBloom(BattleEffectLoader *loader, int slot, int unused);
void BattleEffectLoader_SetBaseFieldSlot(BattleEffectLoader *loader, int slot, int unused);
void BattleEffectLoader_SetFieldSlot(BattleEffectLoader *loader, int slot, int unused);
void BattleEffectLoader_SetHouguFieldIds(BattleEffectLoader *loader, int *ids, unsigned int count, int unused);
void BattleEffectLoader_StartLoad(BattleEffectLoader *loader);
void BattleEffectLoader_UpdateUnitPacks(BattleEffectLoader *loader);
#ifdef __cplusplus
}
#endif

#endif
