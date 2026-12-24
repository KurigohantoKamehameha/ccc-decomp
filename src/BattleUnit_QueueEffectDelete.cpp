#include "game/unit_events.h"

extern "C" void BattleUnit_RunEffectEvents(BattleUnit *);

extern "C" void BattleUnit_QueueEffectDelete(BattleUnit *owner, int index, int value, int state, int extra)
{
    if (index < 0) {
        return;
    }

    UnitEffectEvent item;
    item.frame = index;
    item.id = value;
    item.cond = extra;
    item.slot = state;
    item.kind = 1;
    owner->effectEvents.push_back(item);
    if (index == owner->frame) {
        BattleUnit_RunEffectEvents(owner);
    }
}
