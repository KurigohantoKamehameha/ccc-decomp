#include "game/unit_events.h"
#include "game/battle_unit_funcs.h"

int BattleUnit_RunDamageNumberEvents(BattleUnit *unit)
{
    if (unit->events1214.size()) {
        List<UnitEvent1214>::iterator it;
        it = unit->events1214.begin();
        while (it != unit->events1214.end()) {
            if ((*it).frame == unit->frame) {
                UnitEvent1214 e = *it;
                BattleUnit_ShowDamageNumber(unit, e.a, e.b, e.c, e.cond);
                it = unit->events1214.erase(it);
            } else
                ++it;
        }
    }
    return 0;
}
