#include "game/battle_unit.h"
#include "game/battle_unit_funcs.h"
#include "game/effect_funcs.h"
#include "game/model_funcs.h"

int BattleUnit_StartEffect(BattleUnit *unit, int id, int slot, int target, int mode, int p5)
{
    if (slot < 0) {
        return 0;
    }
    int r0 = BattleUnit_CheckCond(unit, p5);
    if (r0 != 0) {
        BattleUnit_CreateEffect((EventState *)unit, id, slot, target, mode, 0);
        int r2 = Effect_NeedsUnitMatrix(id, unit->kind);
        if (r2 == 0) {
            return r0;
        }
        Model_GetWorldMatrixById((Model *)((char *)unit->actor + 1008), 0, ((char *)&unit->effectMatrix));
        return r0;
    }
    return r0;
}
