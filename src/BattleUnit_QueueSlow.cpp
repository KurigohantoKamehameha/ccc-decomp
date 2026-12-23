#include "game/unit_events.h"


extern "C" void BattleUnit_QueueSlow(BattleUnit *owner, int index, int count, int value, int extra)
{
    if (index < 0 || count <= 0) {
        return;
    }

    UnitEvent11EC item;
    item.frame = index;
    item.a = count;
    item.b = value;
    item.cond = extra;
    owner->events11EC.push_back(item);
}
