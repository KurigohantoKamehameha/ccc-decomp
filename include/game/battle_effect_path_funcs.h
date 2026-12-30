#ifndef GAME_BATTLE_EFFECT_PATH_FUNCS_H
#define GAME_BATTLE_EFFECT_PATH_FUNCS_H

typedef struct BattleEffectPath BattleEffectPath;

#ifdef __cplusplus
extern "C" {
#endif
void BattleEffectPath_Clear(BattleEffectPath *entry);
BattleEffectPath *BattleEffectPath_Ctor(BattleEffectPath *entry);
int BattleEffectPath_Set(BattleEffectPath *entry, const char *name, const char *ext);
#ifdef __cplusplus
}
#endif

#endif
