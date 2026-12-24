#include "game/unit_events.h"
#include "game/battle_unit_funcs.h"
#include "game/effect_funcs.h"
#include "game/effect_system_funcs.h"
#include "game/list_funcs.h"

void BattleUnit_DeleteAllEffects(BattleUnit *unit)
{
    if (unit->effectHandles.size()) {
        List<UnitEffectHandle>::iterator it;
        for (it = unit->effectHandles.begin(); it != unit->effectHandles.end(); it++) {
            UnitEffectHandle e = *it;
            if (EffectSystem_IsAlive((int)((BattleObject *)e.effect)))
                Effect_Delete((Effect *)e.effect);
        }
        List_ClearNoFail_0899FEF8((ListHead *)&unit->effectHandles);
    }
}
