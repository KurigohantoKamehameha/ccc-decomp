#include "game/unit_events.h"

extern "C" int func_0886BE64(BattleUnit *, const char *, int, int);

extern "C" int func_0886BCDC(BattleUnit *owner)
{
    if (owner->textEvents.size()) {
        List<UnitTextEvent>::iterator it = owner->textEvents.begin();
        while (it != owner->textEvents.end()) {
            if ((*it).frame == owner->frame) {
                UnitTextEvent event = *it;
                func_0886BE64(owner, event.text, event.value, event.cond);
                it = owner->textEvents.erase(it);
            } else {
                ++it;
            }
        }
    }
    return 0;
}
