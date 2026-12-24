#include "game/unit_events.h"

extern "C" void BattleUnit_FadeIf(BattleUnit *, int, int, int);

extern "C" int BattleUnit_RunFadeEvents(BattleUnit *unit)
{
    if (unit->events1228.size()) {
        List<UnitEvent1228>::iterator it;
        it = unit->events1228.begin();
        while (it != unit->events1228.end()) {
            if ((*it).frame == unit->frame) {
                UnitEvent1228 e = *it;
                BattleUnit_FadeIf(unit, e.a, e.b, e.cond);
                it = unit->events1228.erase(it);
            } else
                ++it;
        }
    }
    return 0;
}
