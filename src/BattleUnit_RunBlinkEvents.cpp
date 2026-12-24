#include "game/unit_events.h"

extern "C" void BattleUnit_SetBlinkMode(BattleUnit *, int, int);

extern "C" int BattleUnit_RunBlinkEvents(BattleUnit *unit)
{
    if (unit->events1210.size()) {
        List<UnitEvent1210>::iterator it;
        it = unit->events1210.begin();
        while (it != unit->events1210.end()) {
            if ((*it).frame == unit->frame) {
                UnitEvent1210 e = *it;
                BattleUnit_SetBlinkMode(unit, e.b, e.cond);
                it = unit->events1210.erase(it);
            } else
                ++it;
        }
    }
    return 0;
}
