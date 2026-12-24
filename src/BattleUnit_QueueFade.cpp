#include "game/unit_events.h"
#include "game/battle_unit_funcs.h"

void BattleUnit_QueueFade(BattleUnit *unit, int frame, int b, int c, int cond)
{
    if (frame < 0)
        return;
    UnitEvent1228 it;
    it.frame = frame;
    it.a = b;
    it.b = c;
    it.cond = cond;
    unit->events1228.push_back(it);
}
