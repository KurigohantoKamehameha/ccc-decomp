#include "game/unit_events.h"

extern "C" void BattleUnit_QueueFar(BattleUnit *unit, int a, float f, int c)
{
    if (a < 0 || f < 0.0f) return;
    UnitEvent1200 it;
    it.frame = a;
    it.f = f;
    it.cond = c;
    unit->events1200.push_back(it);
}
