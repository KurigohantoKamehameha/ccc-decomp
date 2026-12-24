#include "game/unit_events.h"
#include "game/battle_unit_funcs.h"

int BattleUnit_RunShakeEvents(BattleUnit *unit)
{
    if (unit->events11DC.size()) {
        List<UnitEvent11DC>::iterator it;
        it = unit->events11DC.begin();
        while (it != unit->events11DC.end()) {
            if ((*it).frame == unit->frame) {
                UnitEvent11DC e = *it;
                BattleUnit_StartShake(unit, e.a, e.b, e.cond, e.x, e.y);
                it = unit->events11DC.erase(it);
            } else
                ++it;
        }
    }
    return 0;
}
