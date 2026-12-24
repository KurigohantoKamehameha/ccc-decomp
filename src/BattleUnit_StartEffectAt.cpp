#include "game/battle_unit.h"
#include "game/battle_unit_funcs.h"
#include "game/effect_funcs.h"
#include "game/model_funcs.h"

extern "C" {
int BattleUnit_StartEffectAt(BattleUnit *unit, int id, int b, int c, float x, float y, float z)
{
    int result = BattleUnit_CheckCond(unit, c);
    if (result) {
        BattleUnit_CreateEffectAt((EventState *)unit, id, b, 0, x, y, z);
        if (Effect_NeedsUnitMatrix(id, unit->kind))
            Model_GetWorldMatrixById((Model *)(((char *)unit->actor) + 0x3F0), 0, unit->effectMatrix);
    }
    return result;
}
}
