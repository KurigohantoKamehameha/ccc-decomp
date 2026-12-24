#include "game/unit_events.h"

struct EffectInstance {
    char p[0x160];
    int key;
};

extern "C" void Effect_Delete(struct EffectInstance *);

extern "C" void BattleUnit_DeleteEffectById(BattleUnit *unit, int k)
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
