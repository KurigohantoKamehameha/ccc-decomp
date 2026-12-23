#include "game/unit_events.h"

extern "C" int BattleUnit_ShowText(BattleUnit *, const char *, int, int);

extern "C" int BattleUnit_RunTextEvents(BattleUnit *owner)
{
    if (owner->textEvents.size()) {
        List<UnitTextEvent>::iterator it = owner->textEvents.begin();
        while (it != owner->textEvents.end()) {
            if ((*it).frame == owner->frame) {
                UnitTextEvent event = *it;
                BattleUnit_ShowText(owner, event.text, event.value, event.cond);
                it = owner->textEvents.erase(it);
            } else {
                ++it;
            }
        }
    }
    return 0;
}
