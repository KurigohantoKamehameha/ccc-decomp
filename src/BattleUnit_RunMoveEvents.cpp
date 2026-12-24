#include "game/unit_events.h"
#include "game/battle_unit_funcs.h"

int BattleUnit_RunMoveEvents(BattleUnit *unit)
{
    if (unit->moveEvents.size()) {
        List<UnitMoveEvent>::iterator it;
        it = unit->moveEvents.begin();
        while (it != unit->moveEvents.end()) {
            if ((*it).frame == unit->frame) {
                UnitMoveEvent e = *it;
                BattleUnit_MoveTo((Unit *)unit, e.a, e.b, e.cond, e.x, e.y, e.z);
                it = unit->moveEvents.erase(it);
            } else
                ++it;
        }
    }
    return 0;
}
