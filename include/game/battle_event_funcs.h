#ifndef GAME_BATTLE_EVENT_FUNCS_H
#define GAME_BATTLE_EVENT_FUNCS_H

typedef struct BattleUnit BattleUnit;

#ifdef __cplusplus
extern "C" {
#endif
void BattleEvent_UpdateDisplay(BattleUnit *unit, unsigned char submit);
#ifdef __cplusplus
}
#endif

#endif
