#ifndef GAME_BATTLE_EFFECT_FUNCS_H
#define GAME_BATTLE_EFFECT_FUNCS_H

struct BattleEffects;
struct Config;
struct Owner;

extern "C" {
void BattleEffect_Close(void);
Owner *BattleEffect_Ctor(Owner *owner, Config *config);
void BattleEffect_Dtor(BattleEffects *effects, int flags);
int BattleEffect_GetBaseFieldSlot(void);
int BattleEffect_GetField(int p0);
int BattleEffect_GetFieldId(void);
int BattleEffect_GetFieldSlot(void);
int BattleEffect_IsCommonLoaded(void);
int BattleEffect_IsUnitPacksLoaded(void);
int BattleEffect_IsVsLoaded(void);
void BattleEffect_LoadHouguFields(void);
bool BattleEffect_Open(int config);
void BattleEffect_ReleaseField(void);
void BattleEffect_ReleaseHouguFields(void);
void BattleEffect_ReleaseVs(void);
void BattleEffect_ReopenPacks(void);
void BattleEffect_RequestCommon(void);
void BattleEffect_RequestField(int map);
void BattleEffect_RequestHouguFields(void);
void BattleEffect_RequestVs(int arg0, int arg1, int arg2, int arg3);
void BattleEffect_RestoreFieldBloom(int p0);
void BattleEffect_SetBaseFieldSlot(int p0);
void BattleEffect_SetFieldSlot(int p0);
void BattleEffect_SetHouguFieldIds(int p0, int p1);
void BattleEffect_StartLoad(void);
void BattleEffect_Trap(void);
void BattleEffect_UpdateCurrentLoad(void);
void BattleEffect_UpdateLoad(void *p0Arg);
void BattleEffect_UpdateUnitPacks(void);
}

#endif
