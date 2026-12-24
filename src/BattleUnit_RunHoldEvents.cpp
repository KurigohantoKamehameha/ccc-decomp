#include "game/unit_events.h"

extern "C" void BattleUnit_Hold(BattleUnit *, int, int, int);

extern "C" int BattleUnit_RunHoldEvents(BattleUnit *unit)
{
    if (unit->events1220.size()) {
        List<UnitEvent1220>::iterator it;
        it = unit->events1220.begin();
        while (it != unit->events1220.end()) {
            if ((*it).frame == unit->frame) {
                UnitEvent1220 e = *it;
                BattleUnit_Hold(unit, e.a, e.b, e.cond);
                it = unit->events1220.erase(it);
            } else
                ++it;
        }
    }
    return 0;
}
