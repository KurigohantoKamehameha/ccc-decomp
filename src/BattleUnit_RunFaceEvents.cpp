#include "game/unit_events.h"

extern "C" void BattleUnit_SelectFace(BattleUnit *, int, int);

extern "C" int BattleUnit_RunFaceEvents(BattleUnit *unit)
{
    if (unit->events120C.size()) {
        List<UnitEvent120C>::iterator it;
        it = unit->events120C.begin();
        while (it != unit->events120C.end()) {
            if ((*it).frame == unit->frame) {
                UnitEvent120C e = *it;
                BattleUnit_SelectFace(unit, e.b, e.cond);
                it = unit->events120C.erase(it);
            } else
                ++it;
        }
    }
    return 0;
}
