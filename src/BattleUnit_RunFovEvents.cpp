#include "game/unit_events.h"
#include "game/battle_unit_funcs.h"

int BattleUnit_RunFovEvents(BattleUnit *unit)
{
    if (unit->events11F8.size()) {
        List<UnitEvent11F8>::iterator it;
        it = unit->events11F8.begin();
        while (it != unit->events11F8.end()) {
            if ((*it).frame == unit->frame) {
                UnitEvent11F8 e = *it;
                BattleUnit_StartFov(e.f, unit, e.b, e.cond);
                it = unit->events11F8.erase(it);
            } else
                ++it;
        }
    }
    return 0;
}
