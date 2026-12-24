#include "game/unit_events.h"

extern "C" void BattleUnit_ChangeField(BattleUnit *, int, int);

extern "C" int BattleUnit_RunFieldEvents(BattleUnit *unit)
{
    if (unit->events1218.size()) {
        List<UnitEvent1218>::iterator it;
        it = unit->events1218.begin();
        while (it != unit->events1218.end()) {
            if ((*it).frame == unit->frame) {
                UnitEvent1218 e = *it;
                BattleUnit_ChangeField(unit, e.b, e.cond);
                it = unit->events1218.erase(it);
            } else
                ++it;
        }
    }
    return 0;
}
