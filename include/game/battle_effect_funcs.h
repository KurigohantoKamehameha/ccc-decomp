#ifndef GAME_BATTLE_EFFECT_FUNCS_H
#define GAME_BATTLE_EFFECT_FUNCS_H

#include "game/addr.h"
#include "game/bool.h"

typedef struct BattleEffectLoader BattleEffectLoader;
typedef struct BattleEffects BattleEffects;
typedef struct Config Config;
typedef struct Owner Owner;

#ifdef __cplusplus
extern "C" {
#endif
void BattleEffect_Close(void);
Owner *BattleEffect_Ctor(Owner *owner, Config *config);
void BattleEffect_Dtor(BattleEffectLoader *effects, int flags);
int BattleEffect_GetBaseFieldSlot(void);
Addr BattleEffect_GetField(Addr slot);
int BattleEffect_GetFieldId(void);
int BattleEffect_GetFieldSlot(void);
int BattleEffect_IsCommonLoaded(void);
int BattleEffect_IsUnitPacksLoaded(void);
int BattleEffect_IsVsLoaded(void);
void BattleEffect_LoadHouguFields(void);
void BattleEffect_ReleaseField(void);
void BattleEffect_ReleaseHouguFields(void);
void BattleEffect_ReleaseVs(void);
void BattleEffect_ReopenPacks(void);
void BattleEffect_RequestCommon(void);
void BattleEffect_RequestField(int map);
void BattleEffect_RequestHouguFields(void);
void BattleEffect_RequestVs(void);
void BattleEffect_RestoreFieldBloom(int slot);
void BattleEffect_SetBaseFieldSlot(int slot);
void BattleEffect_SetFieldSlot(int slot);
void BattleEffect_SetHouguFieldIds(int *ids, int count);
void BattleEffect_StartLoad(void);
void BattleEffect_Trap(void);
void BattleEffect_UpdateCurrentLoad(void);
void BattleEffect_UpdateLoad(BattleEffectLoader *loader);
void BattleEffect_UpdateUnitPacks(void);
#ifdef __cplusplus
bool BattleEffect_Open(Addr config);
}
#endif

#endif
