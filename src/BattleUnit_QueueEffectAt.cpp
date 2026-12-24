#include "game/unit_events.h"

extern "C" void BattleUnit_RunEffectEvents(BattleUnit *);

extern "C" void BattleUnit_QueueEffectAt(
    BattleUnit *owner, int index, int value, int extra, int flags, float x, float y, float z)
{
    if (index < 0) {
        return;
    }

    UnitEffectEvent item;
    item.frame = index;
    item.id = value;
    item.target = -1;
    item.cond = extra;
    item.flags = flags;
    item.mode = -1;
    item.slot = 0;
    item.x = x;
    item.y = y;
    item.z = z;
    item.kind = 0;
    owner->effectEvents.push_back(item);
    if (index == owner->frame) {
        BattleUnit_RunEffectEvents(owner);
    }
}
