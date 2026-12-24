#include "game/unit_events.h"

extern "C" void BattleUnit_QueueActionVoice(BattleUnit *unit, int a, int b, int c)
{
    if (a < 0) return;
    UnitEvent122C it;
    it.frame = a;
    it.b = b;
    it.cond = c;
    unit->events122C.push_back(it);
}
