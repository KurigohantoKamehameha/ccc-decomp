#include "game/unit_events.h"

extern "C" void BattleUnit_MoveTo(BattleUnit *, int, int, int, float, float, float);

extern "C" int BattleUnit_RunMoveEvents(BattleUnit *unit)
{
    if (unit->moveEvents.size()) {
        List<UnitMoveEvent>::iterator it;
        it = unit->moveEvents.begin();
        while (it != unit->moveEvents.end()) {
            if ((*it).frame == unit->frame) {
                UnitMoveEvent e = *it;
                BattleUnit_MoveTo(unit, e.a, e.b, e.cond, e.x, e.y, e.z);
                it = unit->moveEvents.erase(it);
            } else
                ++it;
        }
    }
    return 0;
}
