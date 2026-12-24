#include "game/unit_events.h"
#include "game/battle_unit_funcs.h"

void BattleUnit_QueueFreeze(BattleUnit *owner, int index, int count, int extra)
{
    if (index < 0 || count <= 0) {
        return;
    }

    UnitEvent11E8 item;
    item.frame = index;
    item.b = count;
    item.cond = extra;
    owner->events11E8.push_back(item);
}
