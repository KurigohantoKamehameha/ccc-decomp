#include "game/unit_events.h"

extern "C" void BattleUnit_SetShift(BattleUnit *, int, int, int, int);

extern "C" int BattleUnit_RunShiftEvents(BattleUnit *unit)
{
    if (unit->events1238.size()) {
        List<UnitEvent1238>::iterator it;
        it = unit->events1238.begin();
        while (it != unit->events1238.end()) {
            if ((*it).frame == unit->frame) {
                UnitEvent1238 e = *it;
                BattleUnit_SetShift(unit, e.a, e.b, e.c, e.cond);
                it = unit->events1238.erase(it);
            } else
                ++it;
        }
    }
    return 0;
}
