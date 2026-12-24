#include "game/unit_events.h"

extern "C" void BattleUnit_StartFov(BattleUnit *, int, int, float);

extern "C" int BattleUnit_RunFovEvents(BattleUnit *unit)
{
    if (unit->events11F8.size()) {
        List<UnitEvent11F8>::iterator it;
        it = unit->events11F8.begin();
        while (it != unit->events11F8.end()) {
            if ((*it).frame == unit->frame) {
                UnitEvent11F8 e = *it;
                BattleUnit_StartFov(unit, e.b, e.cond, e.f);
                it = unit->events11F8.erase(it);
            } else
                ++it;
        }
    }
    return 0;
}
