#include "game/battle.h"
#include "game/battle_unit_funcs.h"
#include "game/effect_type_funcs.h"

inline bool IsSealed(const BattleUnit *unit, int status)
{
    return (unit->statusMask & (1u << status)) != 0;
}

void BattleUnit_TickSeals(BattleUnit *unit, unsigned char phase)
{
    if (!unit->statusMask)
        return;
    for (int i = 0; i < 4; ++i) {
        if (IsSealed(unit, i)) {
            int tick = EffectType_TicksInPhase(unit->statusTypes[i], phase);
            int expired = 0;
            if (tick && unit->statusTypes[i] != 3 && --unit->statusValues[i] < 0)
                expired = 1;
            if (expired) {
                unit->statusMask &= ~(1u << i);
                unit->statusValues[i] = 0;
                unit->statusTypes[i] = 0;
            }
        }
    }
}
