#include "game/unit_events.h"

extern "C" void BattleUnit_QueueScreenFade(BattleUnit *unit, int a, int b, int c, int d, int e, int g)
{
    if (a < 0) return;
    UnitEvent121C it;
    it.frame = a;
    it.a = b;
    it.b = c;
    it.c = d;
    it.d = e;
    it.cond = g;
    unit->events121C.push_back(it);
}
