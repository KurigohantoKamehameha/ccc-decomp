#include "game/unit_events.h"

extern "C" void BattleUnit_QueueHold(BattleUnit *unit, int a, int b, int c, int d)
{
    if (a < 0) return;
    UnitEvent1220 it;
    it.frame = a;
    it.a = b;
    it.b = c;
    it.cond = d;
    unit->events1220.push_back(it);
}
