#include "game/unit_events.h"
#include "game/battle_unit_funcs.h"
#include "game/effect_funcs.h"

struct EffectInstance {
    char p[0x160];
    int key;
};

void BattleUnit_DeleteEffectById(BattleUnit *unit, int k)
{
    if (unit->effectHandles.size()) {
        List<UnitEffectHandle>::iterator it = unit->effectHandles.begin();
        while (it != unit->effectHandles.end()) {
            UnitEffectHandle e = *it;
            if (e.effect && (e.effect)->key == k) {
                Effect_Delete((Effect *)e.effect);
                it = unit->effectHandles.erase(it);
            } else
                ++it;
        }
    }
}
