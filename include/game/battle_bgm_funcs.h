#ifndef GAME_BATTLE_BGM_FUNCS_H
#define GAME_BATTLE_BGM_FUNCS_H

#ifdef __cplusplus
extern "C" {
#endif
int BattleBgm_Find(int first, int second, int third);
void BattleBgm_FreeTable(void);
int BattleBgm_LoadTable(void);
#ifdef __cplusplus
}
#endif

#endif
