#include "game/unit_events.h"
#include "game/battle_unit_funcs.h"

void BattleUnit_QueueZoom(BattleUnit *owner, int index, int value, int extra, int flags, float amount)
{
    if (!owner || index < 0) {
        return;
    }

    UnitEvent1234 item;
    item.frame = index;
    item.a = value;
    item.f = amount;
    item.c = extra;
    item.cond = flags;
    owner->events1234.push_back(item);
}
