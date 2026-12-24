#include "game/unit_events.h"
#include "game/battle_unit_funcs.h"

void BattleUnit_QueueFace(BattleUnit *unit, int a, int b, int c)
{
    if (a < 0 || b < 0)
        return;
    UnitEvent120C it;
    it.frame = a;
    it.b = b;
    it.cond = c;
    unit->events120C.push_back(it);
}
