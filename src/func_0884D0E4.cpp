#include "game/battle_movement.h"

extern "C" {
void func_08846008(BattleUnit *, int, int);
void func_0884E400(Battle *, int, UnitPosition *, UnitPosition *);
void func_08845964(BattleUnit *);
void Actor_SetBlinkMode(int, int);
void func_08841F10(BattleUnit *, int, int);

static inline int HasUnit(BattleUnit **units, int i)
{
    if (i < 0 || i >= 4) return 0;
    return units[i] != 0;
}

void func_0884D0E4(Battle *battle)
{
    BattleUnit **units = battle->units;
    BattleUnit *first = units[0];
    if (first) {
        func_08846008(first, 0, 0);
        func_088673F8(first, 1, 3, 0);
        func_088673F8(first, 0, 4, 0);
        first->speed = 2.0f;
        first->frames = 10;
        UnitPosition *positions = D_08A2D670;
        func_0884E400(battle, 0, positions, positions + 1);
        Unit_Position(first) = positions[0];
        func_08845964(first);
    }
    BattleUnit *second = units[1];
    if (second) {
        UnitPosition *positions = D_08A2D670;
        Unit_Position(second) = positions[1];
        func_08845964(second);
    }
    for (int i = 0; i < 4; ++i) {
        if (HasUnit(units, i)) {
            BattleUnit *unit = Battle_UnitAt(units, i);
            Actor_SetBlinkMode((int)unit->actor, 2);
            if (i >= 2) func_08841F10(Battle_UnitAt(units, i), 0, 0);
        }
    }
}
}
