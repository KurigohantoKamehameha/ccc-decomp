#include "game/unit_events.h"
#include "game/battle_unit_funcs.h"

void BattleUnit_QueueScreenFade(BattleUnit *unit, int frame, int b, int c, int d, int e, int cond)
{
    if (frame < 0)
        return;
    UnitEvent121C it;
    it.frame = frame;
    it.a = b;
    it.b = c;
    it.c = d;
    it.d = e;
    it.cond = cond;
    unit->events121C.push_back(it);
}
