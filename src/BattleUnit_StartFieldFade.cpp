extern "C" {
#include "game/battle.h"
#include "game/battle_unit.h"
#include "game/battle_effect_funcs.h"
#include "game/battle_funcs.h"
#include "game/battle_unit_funcs.h"
#include "game/field_map_funcs.h"
}

int BattleUnit_StartFieldFade(BattleUnit *unit, int a, int b, int c)
{
    Battle *bt = Battle_Get();
    if (!bt) {
        return 0;
    }
    {
        int act = Battle_CurAction(bt);
        if (act == 11 || act == 12) {
            if (act == 11 && unit->side == 0) {
                return 0;
            }
            if (act == 12 && unit->side == 1) {
                return 0;
            }
        }
    }
    if (!BattleUnit_CheckCond(unit, c)) {
        return 0;
    }
    for (int i = 0; i < 3; i++) {
        void *x = (void *)BattleEffect_GetField(i);
        if (x) {
            if (a == 0)
                FieldMap_FadeDark((unsigned int *)x, b);
            else if (a == 1)
                FieldMap_FadeBack((unsigned int *)x, b);
        }
    }
    return 0;
}
