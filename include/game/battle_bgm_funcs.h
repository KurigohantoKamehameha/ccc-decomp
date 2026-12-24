#ifndef GAME_BATTLE_BGM_FUNCS_H
#define GAME_BATTLE_BGM_FUNCS_H

extern "C" {
int BattleBgm_Find(int pa, int pb, int pc);
void BattleBgm_FreeTable(void);
int BattleBgm_LoadTable(void);
}

#endif
