#include "game/unit_events.h"
#include "game/battle_unit_funcs.h"

void BattleUnit_QueuePropShow(BattleUnit *owner, int index, unsigned char enabled, int value, int extra)
{
    if (index < 0) {
        return;
    }

    UnitEvent1244 item;
    item.frame = index;
    item.a = enabled;
    item.b = value;
    item.cond = extra;
    owner->events1244.push_back(item);
}
