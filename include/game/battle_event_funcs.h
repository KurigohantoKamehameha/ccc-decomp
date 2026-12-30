#ifndef GAME_BATTLE_EVENT_FUNCS_H
#define GAME_BATTLE_EVENT_FUNCS_H

#include "game/bool.h"

typedef struct BattleUnit BattleUnit;

#ifdef __cplusplus
extern "C" {
#endif
void BattleEvent_UpdateDisplay(BattleUnit *unit, bool submit);
#ifdef __cplusplus
}
#endif

#endif
