#include "game/battle_movement.h"
#include "game/battle_funcs.h"
#include "game/battle_unit_funcs.h"
#include "game/look_at_funcs.h"

extern "C" {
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
                LookAt_ClearPendingFlag1((ActorMotion *)((char *)actor + 0x630));
                unit->ready = 1;
            }
        }
    }
    for (int i = 0; i < 4; ++i) {
        BattleUnit *unit = Battle_UnitAt(battle->units, i);
        if (unit)
            BattleUnit_Update(unit);
    }
}
}
