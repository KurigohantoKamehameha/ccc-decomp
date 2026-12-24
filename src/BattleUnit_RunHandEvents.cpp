#include "game/unit_events.h"
#include "game/battle_unit_funcs.h"

int BattleUnit_RunHandEvents(BattleUnit *unit)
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
