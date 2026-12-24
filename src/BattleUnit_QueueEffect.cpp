#include "game/unit_events.h"
#include "game/battle_unit_funcs.h"

void BattleUnit_QueueEffect(BattleUnit *owner, int index, int value, int target, int extra, int flags, int mode, int state)
{
    if ((index | target) < 0) {
        return;
    }

    UnitEffectEvent item;
    item.frame = index;
    item.id = value;
    item.target = target;
    item.cond = extra;
    item.flags = flags;
    item.mode = mode;
    item.slot = state;
    item.kind = 0;
    owner->effectEvents.push_back(item);
    if (index == owner->frame) {
        BattleUnit_RunEffectEvents(owner);
    }
}
