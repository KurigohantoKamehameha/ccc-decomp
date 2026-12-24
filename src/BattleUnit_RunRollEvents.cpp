#include "game/unit_events.h"
#include "game/battle_unit_funcs.h"

int BattleUnit_RunRollEvents(BattleUnit *unit)
{
    if (unit->events11F4.size()) {
        List<UnitEvent11F4>::iterator it;
        it = unit->events11F4.begin();
        while (it != unit->events11F4.end()) {
            if ((*it).frame == unit->frame) {
                UnitEvent11F4 e = *it;
                BattleUnit_StartRoll(e.f, unit, e.b, e.cond);
                it = unit->events11F4.erase(it);
            } else
                ++it;
        }
    }
    return 0;
}
