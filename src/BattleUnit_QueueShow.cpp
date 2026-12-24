#include "game/unit_events.h"
#include "game/battle_unit_funcs.h"

void BattleUnit_QueueShow(BattleUnit *owner, int index, unsigned char enabled, int kind, int extra)
{
    if (index < 0) {
        return;
    }
    if (kind < 0) {
        return;
    }
    if (kind >= 6) {
        return;
    }

    UnitEvent11E0 item;
    item.frame = index;
    item.a = enabled;
    item.b = kind;
    item.cond = extra;
    owner->events11E0.push_back(item);
}
