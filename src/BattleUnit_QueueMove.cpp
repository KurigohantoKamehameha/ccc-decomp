#include "game/unit_events.h"
#include "game/battle_unit_funcs.h"

void BattleUnit_QueueMove(BattleUnit *owner, int index, int value, int extra, int flags, float x, float y, float z)
{
    if (index < 0) {
        return;
    }

    UnitMoveEvent item;
    item.frame = index;
    item.a = value;
    item.b = extra;
    item.x = x;
    item.y = y;
    item.z = z;
    item.cond = flags;
    owner->moveEvents.push_back(item);
}
