#include "game/unit_events.h"
extern "C" int BattleUnit_TakeSkillHit(BattleUnit *s)
{
    if (s->messages.size()) {
        List<UnitMessage>::iterator it, old;
        it = s->messages.begin();
        while (it != s->messages.end()) {
            if ((*it).frame == s->frame) {
                *(UnitMessage *)&s->f1260 = UnitMessage(*it);
                it = s->messages.erase(it);
                return 1;
            } else if ((*it).frame < s->frame)
                it = s->messages.erase(it);
            else {
                old.node = it.node;
                ++it;
            }
        }
    }
    return 0;
}
