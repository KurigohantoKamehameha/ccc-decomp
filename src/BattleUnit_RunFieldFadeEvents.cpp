#include "game/unit_events.h"

extern "C" void BattleUnit_StartFieldFade(BattleUnit *, int, int, int);

extern "C" int BattleUnit_RunFieldFadeEvents(BattleUnit *unit)
{
    if (unit->events1224.size()) {
        List<UnitEvent1224>::iterator it;
        it = unit->events1224.begin();
        while (it != unit->events1224.end()) {
            if ((*it).frame == unit->frame) {
                UnitEvent1224 e = *it;
                BattleUnit_StartFieldFade(unit, e.a, e.c, 0);
                it = unit->events1224.erase(it);
            } else
                ++it;
        }
    }
    return 0;
}
