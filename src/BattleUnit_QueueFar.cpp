#include "game/unit_events.h"
#include "game/battle_unit_funcs.h"

void BattleUnit_QueueFar(BattleUnit *unit, int frame, float f, int cond)
{
    if (frame < 0 || f < 0.0f)
        return;
    UnitEvent1200 it;
    it.frame = frame;
    it.f = f;
    it.cond = cond;
    unit->events1200.push_back(it);
}
