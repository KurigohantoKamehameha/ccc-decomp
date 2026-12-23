#include "game/unit_events.h"


extern "C" void func_0886C1CC(BattleUnit *);
extern "C" void func_08867C94(BattleUnit *owner, int index, int value, int state, int extra)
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
        func_0886C1CC(owner);
    }
}
