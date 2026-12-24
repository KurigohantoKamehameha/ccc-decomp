#include "game/unit_events.h"

extern "C" void BattleUnit_ActionVoiceIf(BattleUnit *, int, int);

extern "C" int BattleUnit_RunActionVoiceEvents(BattleUnit *unit)
{
    if (unit->events122C.size()) {
        List<UnitEvent122C>::iterator it;
        it = unit->events122C.begin();
        while (it != unit->events122C.end()) {
            if ((*it).frame == unit->frame) {
                UnitEvent122C e = *it;
                BattleUnit_ActionVoiceIf(unit, e.b, e.cond);
                it = unit->events122C.erase(it);
            } else
                ++it;
        }
    }
    return 0;
}
