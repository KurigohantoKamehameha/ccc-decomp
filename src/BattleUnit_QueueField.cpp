#include "game/unit_events.h"

extern "C" void BattleUnit_QueueField(BattleUnit *unit, int frame, int b, int cond)
{
    if (frame < 0)
        return;
    UnitEvent1218 it;
    it.frame = frame;
    it.b = b;
    it.cond = cond;
    unit->events1218.push_back(it);
}
