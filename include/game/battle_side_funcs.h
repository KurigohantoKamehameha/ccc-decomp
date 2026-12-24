#ifndef GAME_BATTLE_SIDE_FUNCS_H
#define GAME_BATTLE_SIDE_FUNCS_H

struct Side;

extern "C" {
Side *BattleSide_Ctor(Side *a);
void BattleSide_Dtor(Side *p, int flag);
}

#endif
