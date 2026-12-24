#include "game/battle_unit_funcs.h"
#include "game/unit_pattern_funcs.h"

extern "C" {
unsigned int UnitPattern_CheckConds(BattleUnit *unit, unsigned int cond1, int param_3, unsigned int cond2, int param_5, unsigned int type, unsigned int value1, unsigned int value2, unsigned int uStackX_0)
{
    int iVar1;
    int iVar2;
    int iVar3;
    unsigned int uVar4;

    iVar1 = BattleUnit_CheckPatternCond((BattleUnitView *)((unsigned int *)unit), cond1, value1);
    iVar2 = BattleUnit_CheckPatternCond((BattleUnitView *)((unsigned int *)unit), cond2, value2);
    iVar3 = BattleUnit_CheckPatternCond((BattleUnitView *)((unsigned int *)unit), type, uStackX_0);
    uVar4 = 0;
    if (param_3 == 0) {
        if (iVar1 != 0 || iVar2 != 0) {
            if (param_5 == 0) {
                uVar4 = 1;
            } else if ((param_5 == 1) && (iVar3 != 0)) {
                uVar4 = 1;
            }
        }
    } else if (((param_3 == 1) && (iVar1 != 0)) && (iVar2 != 0)) {
        if (param_5 == 0) {
            uVar4 = 1;
        } else if ((param_5 == 1) && (iVar3 != 0)) {
            uVar4 = 1;
        }
    }
    return uVar4;
}
}
