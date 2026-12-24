#include "game/unit_events.h"

extern "C" void BattleUnit_SetBloom(BattleUnit *, int, int, int, int, int);

extern "C" int BattleUnit_RunBloomEvents(BattleUnit *unit)
{
    if (unit->events123C.size()) {
        List<UnitEvent123C>::iterator it = unit->events123C.begin();
        while (it != unit->events123C.end()) {
            if ((*it).frame == unit->frame) {
                UnitEvent123C e = *it;
                BattleUnit_SetBloom(unit, e.a, e.b, e.c, e.d, e.cond);
                it = unit->events123C.erase(it);
            } else
                ++it;
        }
    }
    return 0;
}
