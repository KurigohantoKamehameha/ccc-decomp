#ifndef GAME_BATTLE_EFFECT_PATHS_FUNCS_H
#define GAME_BATTLE_EFFECT_PATHS_FUNCS_H

typedef struct BattleEffectPath BattleEffectPath;
typedef struct BattleEffectPaths BattleEffectPaths;

#ifdef __cplusplus
extern "C" {
#endif
BattleEffectPaths *BattleEffectPaths_Ctor(BattleEffectPaths *paths);
BattleEffectPath *BattleEffectPaths_GetCommon(BattleEffectPaths *paths);
const char *BattleEffectPaths_GetCommonPak(BattleEffectPaths *paths);
char *BattleEffectPaths_GetUnit(BattleEffectPaths *paths, int index);
char *BattleEffectPaths_GetVsPak(BattleEffectPaths *paths);
BattleEffectPath *BattleEffectPaths_GetVsPath(BattleEffectPaths *paths);
void BattleEffectPaths_SetCommon(BattleEffectPaths *paths, const char *name);
void BattleEffectPaths_SetUnit(BattleEffectPaths *paths, const char *name, int index);
void BattleEffectPaths_SetVs(BattleEffectPaths *paths, const char *name);
#ifdef __cplusplus
}
#endif

#endif
