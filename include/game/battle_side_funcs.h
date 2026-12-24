#ifndef GAME_BATTLE_SIDE_FUNCS_H
#define GAME_BATTLE_SIDE_FUNCS_H

typedef struct Side Side;

#ifdef __cplusplus
extern "C" {
#endif
Side *BattleSide_Ctor(Side *a);
void BattleSide_Dtor(Side *p, int flag);
#ifdef __cplusplus
}
#endif

#endif
