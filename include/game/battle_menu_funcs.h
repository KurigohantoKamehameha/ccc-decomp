#ifndef GAME_BATTLE_MENU_FUNCS_H
#define GAME_BATTLE_MENU_FUNCS_H

typedef struct BattleHud BattleHud;

#ifdef __cplusplus
extern "C" {
#endif
void BattleMenu_Dtor(BattleHud *screen, unsigned int flags);
void BattleMenu_Unload(BattleHud *hud);
#ifdef __cplusplus
}
#endif

#endif
