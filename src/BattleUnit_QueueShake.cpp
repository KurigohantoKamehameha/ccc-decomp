#include "game/unit_events.h"
#include "game/battle_unit_funcs.h"

void BattleUnit_QueueShake(BattleUnit *owner, int index, int value, int extra, int flags, float first, float second)
{
    if (index < 0) {
        return;
    }

    UnitEvent11DC item;
    item.frame = index;
    item.a = value;
    item.b = extra;
    item.x = first;
    item.y = second;
    item.cond = flags;
    owner->events11DC.push_back(item);
}
