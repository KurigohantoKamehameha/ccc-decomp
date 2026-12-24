extern "C" {
#include "game/battle.h"
#include "game/battle_unit.h"
}

extern "C" int BattleUnit_CheckCond(BattleUnit *, int);
extern "C" void *BattleEffect_GetField(int);
extern "C" void FieldMap_FadeDark(void *, int);
extern "C" void FieldMap_FadeBack(void *, int);

extern "C" int BattleUnit_StartFieldFade(BattleUnit *unit, int a, int b, int c)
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
        void *x = BattleEffect_GetField(i);
        if (x) {
            if (a == 0)
                FieldMap_FadeDark(x, b);
            else if (a == 1)
                FieldMap_FadeBack(x, b);
        }
    }
    return 0;
}
