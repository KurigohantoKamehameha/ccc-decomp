#include "game/unit_events.h"

extern "C" void BattleUnit_Show(BattleUnit *, unsigned char, int, int);

extern "C" int BattleUnit_RunShowEvents(BattleUnit *unit)
{
    if (unit->events11E0.size()) {
        List<UnitEvent11E0>::iterator it;
        it = unit->events11E0.begin();
        while (it != unit->events11E0.end()) {
            if ((*it).frame == unit->frame) {
                UnitEvent11E0 e = *it;
                BattleUnit_Show(unit, e.a, e.b, e.cond);
                it = unit->events11E0.erase(it);
            } else
                ++it;
        }
    }
    return 0;
}
