#include "game/unit_events.h"
#include "game/battle_unit_funcs.h"
#include "game/effect_system_funcs.h"

void BattleUnit_UpdateEffects(BattleUnit *unit)
{
    if (unit->effectHandles.size()) {
        List<UnitEffectHandle>::iterator it = unit->effectHandles.begin();
        while (it != unit->effectHandles.end()) {
            UnitEffectHandle e = *it;
            if ((unsigned int)e.flags & 2)
                BattleUnit_PlaceEffect(unit, (BattleObject *)e.effect, e.c, -1, e.b);
            if (!EffectSystem_IsAlive((int)((BattleObject *)e.effect)))
                it = unit->effectHandles.erase(it);
            else
                ++it;
        }
    }
}
