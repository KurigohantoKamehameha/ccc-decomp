#include "game/unit_events.h"

extern "C" void BattleUnit_StartRoll(BattleUnit *, int, int, float);

extern "C" int BattleUnit_RunRollEvents(BattleUnit *unit)
{
    if (unit->events11F4.size()) {
        List<UnitEvent11F4>::iterator it;
        it = unit->events11F4.begin();
        while (it != unit->events11F4.end()) {
            if ((*it).frame == unit->frame) {
                UnitEvent11F4 e = *it;
                BattleUnit_StartRoll(unit, e.b, e.cond, e.f);
                it = unit->events11F4.erase(it);
            } else
                ++it;
        }
    }
    return 0;
}
