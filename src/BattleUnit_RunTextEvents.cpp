#include "game/unit_events.h"
#include "game/battle_unit_funcs.h"

int BattleUnit_RunTextEvents(BattleUnit *owner)
{
    if (owner->textEvents.size()) {
        List<UnitTextEvent>::iterator it = owner->textEvents.begin();
        while (it != owner->textEvents.end()) {
            if ((*it).frame == owner->frame) {
                UnitTextEvent event = *it;
                BattleUnit_ShowText(owner, (int)event.text, event.value, event.cond);
                it = owner->textEvents.erase(it);
            } else {
                ++it;
            }
        }
    }
    return 0;
}
