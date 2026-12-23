#include "game/unit_events.h"


extern "C" void func_0886C1CC(BattleUnit *);
extern "C" void func_08867A38(BattleUnit *owner, int index, int value, int target, int extra, int flags, int mode, int state)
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
        func_0886C1CC(owner);
    }
}
