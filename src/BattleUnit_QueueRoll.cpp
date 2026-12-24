#include "game/unit_events.h"
#include "game/battle_unit_funcs.h"

void BattleUnit_QueueRoll(BattleUnit *owner, int index, unsigned int value, int extra, float amount)
{
    if ((int)(value | index) < 0) {
        return;
    }

    UnitEvent11F4 item;
    item.frame = index;
    item.f = amount;
    item.b = value;
    item.cond = extra;
    owner->events11F4.push_back(item);
}
