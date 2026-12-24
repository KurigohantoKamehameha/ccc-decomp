#include "game/unit_events.h"
#include "game/battle_unit_funcs.h"

void BattleUnit_QueueHands(BattleUnit *unit, int a, int b, int c, int d)
{
    if (a < 0 || b < 0 || c < 0)
        return;
    UnitHandEvent it;
    it.frame = a;
    it.a = b;
    it.b = c;
    it.cond = d;
    unit->handEvents.push_back(it);
}
