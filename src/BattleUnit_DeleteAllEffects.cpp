#include "game/unit_events.h"
extern "C" int EffectSystem_IsAlive(struct EffectInstance *);
extern "C" void Effect_Delete(struct EffectInstance *);
extern "C" void List_ClearNoFail_0899FEF8(List<UnitEffectHandle> *);

extern "C" void BattleUnit_DeleteAllEffects(BattleUnit *unit)
{
    if (unit->effectHandles.size()) {
        List<UnitEffectHandle>::iterator it;
        for (it = unit->effectHandles.begin(); it != unit->effectHandles.end(); it++) {
            UnitEffectHandle e = *it;
            if (EffectSystem_IsAlive(e.effect))
                Effect_Delete(e.effect);
        }
        List_ClearNoFail_0899FEF8(&unit->effectHandles);
    }
}
