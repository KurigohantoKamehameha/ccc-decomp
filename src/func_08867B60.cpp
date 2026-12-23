#include "game/unit_events.h"


extern "C" void func_0886C1CC(BattleUnit *);
extern "C" void func_08867B60(BattleUnit *owner, int index, int value, int extra, int flags, float x, float y, float z)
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
        func_0886C1CC(owner);
    }
}
