#include "game/unit_events.h"
#include "game/battle_unit_funcs.h"

void BattleUnit_QueueWeapon(BattleUnit *unit, int a, int b, int c, int d)
{
    if (a < 0 || b < 0 || c < 0)
        return;
    UnitWeaponEvent it;
    it.frame = a;
    it.a = b;
    it.b = c;
    it.cond = d;
    unit->weaponEvents.push_back(it);
}
