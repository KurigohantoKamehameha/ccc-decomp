#ifndef GAME_BATTLE_SIDE_FUNCS_H
#define GAME_BATTLE_SIDE_FUNCS_H

#include "game/battle.h"

#ifdef __cplusplus
extern "C" {
#endif
BattleSide *BattleSide_Ctor(BattleSide *a);
void BattleSide_Dtor(BattleSide *p, int flag);
#ifdef __cplusplus
}

// A copy of one side's plan; Battle_GetSide returns it by value.
struct BattleSideCopy : BattleSide {
    BattleSideCopy() { BattleSide_Ctor(this); }

    ~BattleSideCopy() { BattleSide_Dtor(this, 2); }
};
#endif

#endif
