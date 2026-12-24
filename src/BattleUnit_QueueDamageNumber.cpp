#include "game/unit_events.h"
#include "game/battle_unit_funcs.h"

void BattleUnit_QueueDamageNumber(BattleUnit *unit, int a, int b, int c, int d, int e)
{
    if (a < 0 || b < 0)
        return;
    UnitEvent1214 it;
    it.frame = a;
    it.a = b;
    it.b = c;
    it.c = d;
    it.cond = e;
    unit->events1214.push_back(it);
}
