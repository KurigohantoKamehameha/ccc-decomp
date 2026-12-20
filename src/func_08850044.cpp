#include "game/battle_movement.h"
#include "game/actor.h"

extern "C" {
void func_0884FB58(Battle *, const UnitPosition *, UnitPosition *, int, int);
void Vfpu_Vec3Sub(UnitPosition *, const UnitPosition *, const UnitPosition *);
void func_08841F10(BattleUnit *, int, int);
void func_08810A1C(ActorMotion *);
void func_08845964(BattleUnit *);

void func_08850044(Battle *battle, int slot)
{
    if (slot < 2 || slot >= 4) return;
    PositionedUnit *unit = (PositionedUnit *)Battle_UnitAt(battle->units, slot);
    if (!unit) return;
    MovingUnit *baseUnit = (MovingUnit *)unit->fC;
    if (!baseUnit) return;

    UnitPosition reference, position, offset, delta;
    UnitPosition *referencePos = &reference;
    UnitPosition *basePos = &position;
    position.x = baseUnit->position.x;
    position.y = baseUnit->position.y;
    position.z = baseUnit->position.z;
    UnitPosition *difference = &delta;
    MovingUnit *referenceUnit = (MovingUnit *)baseUnit->f4;
    reference.x = referenceUnit->position.x;
    reference.y = referenceUnit->position.y;
    reference.z = referenceUnit->position.z;
    Vfpu_Vec3Sub(difference, referencePos, basePos);

    offset.x = delta.x;
    offset.y = delta.y;
    offset.z = delta.z;
    func_0884FB58(battle, &offset, &position, slot == 3, 1);
    unit->position = position;
    func_08841F10(unit, 1, 1);
    Actor *actor = (Actor *)unit->id;
    if (actor) {
        func_08810A1C(&actor->motion);
        unit->ready = 1;
    }
    func_08845964(unit);
}
}
