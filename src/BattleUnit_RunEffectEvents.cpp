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
                    } else if (e.slot == 1 && owner->foe) {
                        if (e.target >= 0)
                            BattleUnit_StartEffect(owner->foe, e.id, e.target, e.flags, e.mode, e.cond);
                        else
                            BattleUnit_StartEffectAt(owner->foe, e.id, e.flags, e.cond, e.x, e.y, e.z);
                    } else if (e.slot == 2 && owner->master) {
                        if (e.target >= 0)
                            BattleUnit_StartEffect(owner->master, e.id, e.target, e.flags, e.mode, e.cond);
                        else
                            BattleUnit_StartEffectAt(owner->master, e.id, e.flags, e.cond, e.x, e.y, e.z);
                    }
                } else {
                    if (!e.slot)
                        BattleUnit_DeleteEffectIf(owner, e.id, e.cond);
                    else if (e.slot == 1 && owner->foe)
                        BattleUnit_DeleteEffectIf(owner->foe, e.id, e.cond);
                    else if (e.slot == 2 && owner->master)
                        BattleUnit_DeleteEffectIf(owner->master, e.id, e.cond);
                }
                it = owner->effectEvents.erase(it);
            } else {
                ++it;
            }
        }
    }
    return 0;
}
