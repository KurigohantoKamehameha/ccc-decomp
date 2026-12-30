#include "game/battle_funcs.h"
#include "game/battle_movement.h"
#include "game/actor.h"
#include "game/vfpu_funcs.h"
#include "game/look_at_funcs.h"
#include "game/battle_unit_funcs.h"

extern "C" {

void Battle_PlaceSupportUnit(Battle *battle, int slot)
{
    if (slot < 2 || slot >= 4)
        return;
    BattleUnit *unit = Battle_UnitAt(battle->units, slot);
    if (!unit)
        return;
    BattleUnit *baseUnit = unit->servant;
    if (!baseUnit)
        return;

    UnitPosition reference, position, offset, delta;
    UnitPosition *referencePos = &reference;
    UnitPosition *basePos = &position;
    position.x = baseUnit->position.x;
    position.y = baseUnit->position.y;
    position.z = baseUnit->position.z;
    UnitPosition *difference = &delta;
    BattleUnit *referenceUnit = baseUnit->foe;
    reference.x = referenceUnit->position.x;
    reference.y = referenceUnit->position.y;
    reference.z = referenceUnit->position.z;
    Vfpu_Vec3Sub(difference, referencePos, basePos);

    offset.x = delta.x;
    offset.y = delta.y;
    offset.z = delta.z;
    Pos3W *direction = (Pos3W *)&offset, *place = (Pos3W *)&position;
    bool side = slot == 3;
    Battle_OffsetSupportPos(battle, direction, place, side, 1);
    Unit_Position(unit) = position;
    BattleUnit_SetTurnTarget(unit, 1, 1);
    Actor *actor = unit->actor;
    if (actor) {
        LookAt_ClearPendingFlag1(&actor->motion);
        unit->ready = 1;
    }
    BattleUnit_Update(unit);
}
}
