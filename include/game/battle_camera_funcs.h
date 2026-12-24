#ifndef GAME_BATTLE_CAMERA_FUNCS_H
#define GAME_BATTLE_CAMERA_FUNCS_H

struct BattleUnit;

extern "C" {
int BattleCamera_GetMoveRow(BattleUnit *battleUnit, BattleUnit *battleUnit2);
}

#endif
