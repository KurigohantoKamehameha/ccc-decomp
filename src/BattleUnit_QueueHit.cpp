#include "game/unit_events.h"
#include "game/battle_unit_funcs.h"

void BattleUnit_QueueHit(BattleUnit *owner, int id, int a0, int b0, int c0, int a1, int b1, int c1, int extra)
{
    PendingEntry item;
    item.owner = owner;
    item.id = id;
    item.first[0] = a0;
    item.second[0] = b0;
    item.third[0] = c0;
    item.first[1] = a1;
    item.second[1] = b1;
    item.third[1] = c1;
    item.extra = extra;
    owner->pendingEntries.push_back(item);
}
