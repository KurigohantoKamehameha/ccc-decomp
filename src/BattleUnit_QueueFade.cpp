#include "game/unit_events.h"

extern "C" void BattleUnit_QueueFade(BattleUnit *unit, int a, int b, int c, int d)
{
    if (a < 0) return;
    UnitEvent1228 it;
    it.frame = a;
    it.a = b;
    it.b = c;
    it.cond = d;
    unit->events1228.push_back(it);
}
