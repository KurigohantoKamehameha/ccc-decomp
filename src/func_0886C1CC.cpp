#include "game/unit_events.h"

extern "C" int func_08867DA4(BattleUnit *, int, int, int, int, int);
extern "C" int func_08867E90(BattleUnit *, int, int, int, float, float, float);
extern "C" int func_08867F50(BattleUnit *, int, int);
extern "C" int func_0886C1CC(BattleUnit *owner)
{
    if (owner->effectEvents.size()) {
        List<UnitEffectEvent>::iterator it;
        it = owner->effectEvents.begin();
        while (it != owner->effectEvents.end()) {
            if (it->frame == owner->frame) {
                UnitEffectEvent e = *it;
                if (!e.kind) {
                    if (!e.slot) {
                        if (e.target >= 0)
                            func_08867DA4(owner, e.id, e.target, e.flags, e.mode, e.cond);
                        else
                            func_08867E90(owner, e.id, e.flags, e.cond, e.x, e.y, e.z);
                    } else if (e.slot == 1 && owner->f4) {
                        if (e.target >= 0)
                            func_08867DA4(owner->f4, e.id, e.target, e.flags, e.mode, e.cond);
                        else
                            func_08867E90(owner->f4, e.id, e.flags, e.cond, e.x, e.y, e.z);
                    } else if (e.slot == 2 && owner->f8) {
                        if (e.target >= 0)
                            func_08867DA4(owner->f8, e.id, e.target, e.flags, e.mode, e.cond);
                        else
                            func_08867E90(owner->f8, e.id, e.flags, e.cond, e.x, e.y, e.z);
                    }
                } else {
                    if (!e.slot) func_08867F50(owner, e.id, e.cond);
                    else if (e.slot == 1 && owner->f4) func_08867F50(owner->f4, e.id, e.cond);
                    else if (e.slot == 2 && owner->f8) func_08867F50(owner->f8, e.id, e.cond);
                }
                it = owner->effectEvents.erase(it);
            } else {
                ++it;
            }
        }
    }
    return 0;
}
