#ifndef GAME_BATTLE_MOVEMENT_H
#define GAME_BATTLE_MOVEMENT_H

extern "C" {
#include "game/battle.h"

struct __attribute__((aligned(16))) UnitPosition {
    float x, y, z;
    UnitPosition() {}
    UnitPosition(const UnitPosition &p) : x(p.x), y(p.y), z(p.z) {}
};

struct MovingUnit : BattleUnit {
    char pad1C[0x14];
    UnitPosition position;
    char pad40[0xF0];
    float speed;
    int frames;
};

extern UnitPosition D_08A2D670[2];
int func_088673F8(BattleUnit *, unsigned char, int, int);
}

#endif
