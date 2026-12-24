#include "game/unit_events.h"

extern "C" void BattleUnit_StartSlow(BattleUnit *, int, int, int);

extern "C" int BattleUnit_RunSlowEvents(BattleUnit *unit)
{
    if (unit->events11EC.size()) {
        List<UnitEvent11EC>::iterator it;
        it = unit->events11EC.begin();
        while (it != unit->events11EC.end()) {
            if ((*it).frame == unit->frame) {
                UnitEvent11EC e = *it;
                BattleUnit_StartSlow(unit, e.a, e.b, e.cond);
                it = unit->events11EC.erase(it);
            } else {
                ++it;
            }
        }
    }
    return 0;
}
