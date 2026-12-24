#include "game/battle_movement.h"
#include "game/actor.h"

extern "C" {
void Battle_OffsetSupportPos(Battle *, const UnitPosition *, UnitPosition *, int, int);
void Vfpu_Vec3Sub(UnitPosition *, const UnitPosition *, const UnitPosition *);
void BattleUnit_SetTurnTarget(BattleUnit *, int, int);
void LookAt_ClearPendingFlag1(ActorMotion *);
void BattleUnit_Update(BattleUnit *);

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
    Battle_OffsetSupportPos(battle, &offset, &position, slot == 3, 1);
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
