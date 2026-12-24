#include "game/unit_events.h"

extern "C" void BattleUnit_SetHands(BattleUnit *, int, int, int);

extern "C" int BattleUnit_RunHandEvents(BattleUnit *unit)
{
    if (unit->handEvents.size()) {
        List<UnitHandEvent>::iterator it;
        it = unit->handEvents.begin();
        while (it != unit->handEvents.end()) {
            if ((*it).frame == unit->frame) {
                UnitHandEvent e = *it;
                BattleUnit_SetHands(unit, e.a, e.b, e.cond);
                it = unit->handEvents.erase(it);
            } else
                ++it;
        }
    }
    return 0;
}
