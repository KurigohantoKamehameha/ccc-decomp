#include "game/unit_events.h"
#include "game/battle_unit_funcs.h"

int BattleUnit_FindNextHit(BattleUnit *owner, PendingEntry *best)
{
    int found = 0;
    if (!owner->pendingEntries.size()) {
        return 0;
    }
    List<PendingEntry>::iterator it;
    it = owner->pendingEntries.begin();
    while (it != owner->pendingEntries.end()) {
        if (best->id == -1 || (*it).id < best->id) {
            *best = *it;
            found = 1;
        }
        ++it;
    }
    return found;
}
