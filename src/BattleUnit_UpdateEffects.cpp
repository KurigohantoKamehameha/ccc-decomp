#include "game/unit_events.h"
extern "C" void BattleUnit_PlaceEffect(BattleUnit *, struct EffectInstance *, int, int, int);
extern "C" int EffectSystem_IsAlive(struct EffectInstance *);

extern "C" void BattleUnit_UpdateEffects(BattleUnit *unit)
{
    if (unit->effectHandles.size()) {
        List<UnitEffectHandle>::iterator it = unit->effectHandles.begin();
        while (it != unit->effectHandles.end()) {
            UnitEffectHandle e = *it;
            if ((unsigned int)e.flags & 2)
                BattleUnit_PlaceEffect(unit, e.effect, e.c, -1, e.b);
            if (!EffectSystem_IsAlive(e.effect))
                it = unit->effectHandles.erase(it);
            else
                ++it;
        }
    }
}
