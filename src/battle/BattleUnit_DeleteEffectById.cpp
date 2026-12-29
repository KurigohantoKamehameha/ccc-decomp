#include "game/effect.h"
#include "game/unit_events.h"
#include "game/battle_unit_funcs.h"
#include "game/effect_funcs.h"

void BattleUnit_DeleteEffectById(BattleUnit *unit, int k)
{
    if (unit->effectHandles.size()) {
        List<UnitEffectHandle>::iterator it = unit->effectHandles.begin();
        while (it != unit->effectHandles.end()) {
            UnitEffectHandle e = *it;
            if (e.effect && (e.effect)->key == k) {
                Effect_Delete(e.effect);
                it = unit->effectHandles.erase(it);
            } else
                ++it;
        }
    }
}
