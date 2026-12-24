#include "game/unit_events.h"

extern "C" void BattleUnit_SetFar(BattleUnit *, int, float);

extern "C" int BattleUnit_RunFarEvents(BattleUnit *unit)
{
    if (unit->events1200.size()) {
        List<UnitEvent1200>::iterator it;
        it = unit->events1200.begin();
        while (it != unit->events1200.end()) {
            if ((*it).frame == unit->frame) {
                UnitEvent1200 e = *it;
                BattleUnit_SetFar(unit, e.cond, e.f);
                it = unit->events1200.erase(it);
            } else
                ++it;
        }
    }
    return 0;
}
