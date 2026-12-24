#include "game/battle_movement.h"
#include "game/actor_funcs.h"

extern "C" {
void BattleUnit_SetState(BattleUnit *, int, int);
void Battle_GetBasePositions(Battle *, int, UnitPosition *, UnitPosition *);
void BattleUnit_Update(BattleUnit *);
void BattleUnit_SetTurnTarget(BattleUnit *, int, int);

static inline int HasUnit(BattleUnit **units, int i)
{
    if (i < 0 || i >= 4)
        return 0;
    return units[i] != 0;
}

void Battle_PlaceForTurn(Battle *battle)
{
    BattleUnit **units = battle->units;
    BattleUnit *first = units[0];
    if (first) {
        BattleUnit_SetState(first, 0, 0);
        BattleUnit_Show(first, 1, 3, 0);
        BattleUnit_Show(first, 0, 4, 0);
        first->speed = 2.0f;
        first->frames = 10;
        UnitPosition *positions = g_BattleBasePositions;
        Battle_GetBasePositions(battle, 0, positions, positions + 1);
        Unit_Position(first) = positions[0];
        BattleUnit_Update(first);
    }
    BattleUnit *second = units[1];
    if (second) {
        UnitPosition *positions = g_BattleBasePositions;
        Unit_Position(second) = positions[1];
        BattleUnit_Update(second);
    }
    for (int i = 0; i < 4; ++i) {
        if (HasUnit(units, i)) {
            BattleUnit *unit = Battle_UnitAt(units, i);
            Actor_SetBlinkMode(unit->actor, 2);
            if (i >= 2)
                BattleUnit_SetTurnTarget(Battle_UnitAt(units, i), 0, 0);
        }
    }
}
}
