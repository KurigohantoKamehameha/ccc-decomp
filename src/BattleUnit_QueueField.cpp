#include "game/unit_events.h"

extern "C" void BattleUnit_QueueField(BattleUnit *unit, int a, int b, int c)
{
    if (a < 0) return;
    UnitEvent1218 it;
    it.frame = a;
    it.b = b;
    it.cond = c;
    unit->events1218.push_back(it);
}
