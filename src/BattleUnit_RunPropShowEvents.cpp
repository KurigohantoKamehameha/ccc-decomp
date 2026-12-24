#include "game/unit_events.h"

extern "C" void BattleUnit_ShowProp(BattleUnit *, unsigned char, int, int);

extern "C" int BattleUnit_RunPropShowEvents(BattleUnit *unit)
{
    if (unit->events1244.size()) {
        List<UnitEvent1244>::iterator it = unit->events1244.begin();
        while (it != unit->events1244.end()) {
            if ((*it).frame == unit->frame) {
                UnitEvent1244 e = *it;
                BattleUnit_ShowProp(unit, e.a, e.b, e.cond);
                it = unit->events1244.erase(it);
            } else
                ++it;
        }
    }
    return 0;
}
