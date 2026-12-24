#include "game/unit_events.h"
#include "game/battle_unit_funcs.h"

int BattleUnit_RunScreenFadeEvents(BattleUnit *unit)
{
    if (unit->events121C.size()) {
        List<UnitEvent121C>::iterator it;
        it = unit->events121C.begin();
        while (it != unit->events121C.end()) {
            if ((*it).frame == unit->frame) {
                UnitEvent121C e = *it;
                BattleUnit_StartScreenFade(unit, e.a, e.b, e.c, e.d, e.cond);
                it = unit->events121C.erase(it);
            } else
                ++it;
        }
    }
    return 0;
}
