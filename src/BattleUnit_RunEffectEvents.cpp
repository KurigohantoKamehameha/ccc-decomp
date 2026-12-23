#include "game/unit_events.h"

extern "C" int BattleUnit_StartEffect(BattleUnit *, int, int, int, int, int);
extern "C" int BattleUnit_StartEffectAt(BattleUnit *, int, int, int, float, float, float);
extern "C" int BattleUnit_DeleteEffectIf(BattleUnit *, int, int);
extern "C" int BattleUnit_RunEffectEvents(BattleUnit *owner)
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
                            BattleUnit_StartEffect(owner, e.id, e.target, e.flags, e.mode, e.cond);
                        else
                            BattleUnit_StartEffectAt(owner, e.id, e.flags, e.cond, e.x, e.y, e.z);
                    } else if (e.slot == 1 && owner->f4) {
                        if (e.target >= 0)
                            BattleUnit_StartEffect(owner->f4, e.id, e.target, e.flags, e.mode, e.cond);
                        else
                            BattleUnit_StartEffectAt(owner->f4, e.id, e.flags, e.cond, e.x, e.y, e.z);
                    } else if (e.slot == 2 && owner->f8) {
                        if (e.target >= 0)
                            BattleUnit_StartEffect(owner->f8, e.id, e.target, e.flags, e.mode, e.cond);
                        else
                            BattleUnit_StartEffectAt(owner->f8, e.id, e.flags, e.cond, e.x, e.y, e.z);
                    }
                } else {
                    if (!e.slot) BattleUnit_DeleteEffectIf(owner, e.id, e.cond);
                    else if (e.slot == 1 && owner->f4) BattleUnit_DeleteEffectIf(owner->f4, e.id, e.cond);
                    else if (e.slot == 2 && owner->f8) BattleUnit_DeleteEffectIf(owner->f8, e.id, e.cond);
                }
                it = owner->effectEvents.erase(it);
            } else {
                ++it;
            }
        }
    }
    return 0;
}
