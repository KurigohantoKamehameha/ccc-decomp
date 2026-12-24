#include "game/unit_events.h"
extern "C" {
#include "game/battle.h"
#include "game/battle_funcs.h"
#include "game/battle_unit_funcs.h"
}

int BattleUnit_TakeHit(BattleUnit *owner)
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
