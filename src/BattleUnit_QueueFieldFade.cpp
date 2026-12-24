#include "game/unit_events.h"

extern "C" void BattleUnit_QueueFieldFade(BattleUnit *unit, int a, int b, int c, int d)
{
    if (a < 0) return;
    UnitEvent1224 it;
    it.frame = a;
    it.a = b;
    it.b = c;
    it.c = d;
    unit->events1224.push_back(it);
}
