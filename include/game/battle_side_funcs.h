#ifndef GAME_BATTLE_SIDE_FUNCS_H
#define GAME_BATTLE_SIDE_FUNCS_H


typedef struct BattleSide BattleSide;

#ifdef __cplusplus
extern "C" {
#endif
BattleSide *BattleSide_Ctor(BattleSide *a);
void BattleSide_Dtor(BattleSide *p, int flag);
#ifdef __cplusplus
}
#endif

#endif
