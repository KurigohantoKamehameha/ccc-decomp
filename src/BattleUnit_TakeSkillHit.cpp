#include "game/unit_events.h"
#include "game/battle_unit_funcs.h"

int BattleUnit_TakeSkillHit(BattleUnit *unit)
{
    if (unit->messages.size()) {
        List<UnitMessage>::iterator it, old;
        it = unit->messages.begin();
        while (it != unit->messages.end()) {
            if ((*it).frame == unit->frame) {
                *(UnitMessage *)&unit->skillHitFrame = UnitMessage(*it);
                it = unit->messages.erase(it);
                return 1;
            } else if ((*it).frame < unit->frame)
                it = unit->messages.erase(it);
            else {
                old.node = it.node;
                ++it;
            }
        }
    }
    return 0;
}
