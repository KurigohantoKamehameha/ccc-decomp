#include "game/unit_events.h"
#include "game/battle_unit_funcs.h"

void BattleUnit_QueueFieldFade(BattleUnit *unit, int frame, int b, int c, int d)
{
    if (frame < 0)
        return;
    UnitEvent1224 it;
    it.frame = frame;
    it.a = b;
    it.b = c;
    it.c = d;
    unit->events1224.push_back(it);
}
