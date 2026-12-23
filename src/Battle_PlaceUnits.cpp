#include "game/battle_movement.h"

extern "C" {
void Battle_GetUnitPositions(Battle *, int, UnitPosition *);
void BattleUnit_SetTurnTarget(BattleUnit *, int, int);
void func_08810A1C(void *);
void BattleUnit_Update(BattleUnit *);

void Battle_PlaceUnits(Battle *battle, int mode)
{
    UnitPosition positions[4];
    Battle_GetUnitPositions(battle, mode, positions);
    for (int i = 0; i < 4; ++i) {
        BattleUnit *unit = Battle_UnitAt(battle->units, i);
        if (unit) {
            Unit_Position(unit) = positions[i];
            BattleUnit_SetTurnTarget(unit, 1, 1);
            int actor = (int)unit->actor;
            if (actor) {
                func_08810A1C((char *)actor + 0x630);
                unit->ready = 1;
            }
        }
    }
    for (int i = 0; i < 4; ++i) {
        BattleUnit *unit = Battle_UnitAt(battle->units, i);
        if (unit) BattleUnit_Update(unit);
    }
}
}
