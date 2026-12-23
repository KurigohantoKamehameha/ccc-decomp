#include "game/unit_events.h"
extern "C" {
#include "game/battle.h"
}

extern "C" int func_0886325C(BattleUnit *owner)
{
    if (owner->pendingEntries.size()) {
        Battle *battle = Battle_Get();
        List<PendingEntry>::iterator it;
        it = owner->pendingEntries.begin();
        while (it != owner->pendingEntries.end()) {
            if ((*it).id == owner->frame) {
                if (battle) {
                    it = owner->pendingEntries.erase(it);
                }
                return 1;
            }
            it++;
        }
    }
    return 0;
}
