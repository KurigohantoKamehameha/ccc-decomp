#include "game/unit_events.h"
#include "game/battle_unit_funcs.h"

void BattleUnit_QueueActionVoice(BattleUnit *unit, int frame, int b, int cond)
{
    if (frame < 0)
        return;
    UnitEvent122C it;
    it.frame = frame;
    it.b = b;
    it.cond = cond;
    unit->events122C.push_back(it);
}
