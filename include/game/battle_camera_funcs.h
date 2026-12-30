#ifndef GAME_BATTLE_CAMERA_FUNCS_H
#define GAME_BATTLE_CAMERA_FUNCS_H

typedef struct BattleUnit BattleUnit;

#ifdef __cplusplus
extern "C" {
#endif
int BattleCamera_GetMoveRow(BattleUnit *attacker, BattleUnit *target);
#ifdef __cplusplus
}
#endif

#endif
