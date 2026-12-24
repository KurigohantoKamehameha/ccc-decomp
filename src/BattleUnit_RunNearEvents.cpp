#include "game/unit_events.h"

extern "C" void BattleUnit_SetNear(BattleUnit *, int, float);

extern "C" int BattleUnit_RunNearEvents(BattleUnit *unit)
{
    if (unit->events11FC.size()) {
        List<UnitEvent11FC>::iterator it;
        it = unit->events11FC.begin();
        while (it != unit->events11FC.end()) {
            if ((*it).frame == unit->frame) {
                UnitEvent11FC e = *it;
                BattleUnit_SetNear(unit, e.cond, e.f);
                it = unit->events11FC.erase(it);
            } else
                ++it;
        }
    }
    return 0;
}
