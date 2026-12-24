#include "game/unit_events.h"
#include "game/battle_unit_funcs.h"

void BattleUnit_QueueShift(BattleUnit *owner, int index, int first, int second, int third, int extra)
{
    if (index < 0) {
        return;
    }

    UnitEvent1238 item;
    item.frame = index;
    item.a = first;
    item.b = second;
    item.c = third;
    item.cond = extra;
    owner->events1238.push_back(item);
}
