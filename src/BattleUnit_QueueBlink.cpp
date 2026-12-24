#include "game/unit_events.h"
#include "game/battle_unit_funcs.h"

void BattleUnit_QueueBlink(BattleUnit *unit, int a, int b, int c)
{
    if (a < 0 || b < 0)
        return;
    UnitEvent1210 it;
    it.frame = a;
    it.b = b;
    it.cond = c;
    unit->events1210.push_back(it);
}
