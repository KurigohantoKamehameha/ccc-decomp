#ifndef GAME_BATTLE_MOVEMENT_H
#define GAME_BATTLE_MOVEMENT_H

extern "C" {
#include "game/battle.h"

struct __attribute__((aligned(16))) UnitPosition {
    float x, y, z;
    UnitPosition() {}
    UnitPosition(const UnitPosition &p) : x(p.x), y(p.y), z(p.z) {}
};

extern UnitPosition g_BattleBasePositions[2];
int BattleUnit_Show(BattleUnit *, unsigned char, int, int);

static inline UnitPosition &Unit_Position(BattleUnit *unit) { return *(UnitPosition *)&unit->position; }
}

#endif
