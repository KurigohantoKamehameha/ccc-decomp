#include "game/unit_events.h"

extern "C" void BattleUnit_StartFreeze(BattleUnit *, int, int);

extern "C" int BattleUnit_RunFreezeEvents(BattleUnit *unit)
{
    if (unit->events11E8.size()) {
        List<UnitEvent11E8>::iterator it;
        it = unit->events11E8.begin();
        while (it != unit->events11E8.end()) {
            if ((*it).frame == unit->frame) {
                UnitEvent11E8 e = *it;
                BattleUnit_StartFreeze(unit, e.b, e.cond);
                it = unit->events11E8.erase(it);
            } else
                ++it;
        }
    }
    return 0;
}
