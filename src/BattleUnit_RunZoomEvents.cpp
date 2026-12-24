#include "game/unit_events.h"

extern "C" void BattleUnit_SetZoom(BattleUnit *, int, int, int, float);

extern "C" int BattleUnit_RunZoomEvents(BattleUnit *unit)
{
    if (unit->events1234.size()) {
        List<UnitEvent1234>::iterator it;
        it = unit->events1234.begin();
        while (it != unit->events1234.end()) {
            if ((*it).frame == unit->frame) {
                UnitEvent1234 e = *it;
                BattleUnit_SetZoom(unit, e.a, e.c, e.cond, e.f);
                it = unit->events1234.erase(it);
            } else
                ++it;
        }
    }
    return 0;
}
