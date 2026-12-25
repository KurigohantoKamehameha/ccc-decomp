#include "game/battle_unit_funcs.h"
#include "game/unit_pattern_funcs.h"

int UnitPattern_IsCommandAllowed(int arg0, int arg1)
{
    return 1;
}

int UnitPattern_GetPriority(int k)
{
    int r;
    switch (k) {
    case 1:
        r = 1;
        break;
    case 2:
        r = 2;
        break;
    case 3:
        r = 3;
        break;
    case 4:
        r = 4;
        break;
    case 5:
        r = 5;
        break;
    case 6:
        r = 6;
        break;
    case 7:
        r = 7;
        break;
    case 8:
        r = 8;
        break;
    case 9:
        r = 9;
        break;
    case 10:
        r = 13;
        break;
    case 11:
        r = 14;
        break;
    case 12:
        r = 15;
        break;
    case 13:
        r = 16;
        break;
    case 14:
        r = 17;
        break;
    case 15:
        r = 18;
        break;
    case 16:
        r = 19;
        break;
    case 17:
        r = 20;
        break;
    case 18:
        r = 21;
        break;
    case 19:
        r = 22;
        break;
    case 20:
        r = 23;
        break;
    case 21:
        r = 24;
        break;
    case 22:
        r = 25;
        break;
    case 23:
        r = 26;
        break;
    case 24:
        r = 27;
        break;
    case 25:
        r = 28;
        break;
    case 26:
        r = 29;
        break;
    case 27:
        r = 30;
        break;
    case 28:
        r = 31;
        break;
    case 29:
        r = 32;
        break;
    case 30:
        r = 34;
        break;
    case 31:
        r = 35;
        break;
    case 32:
        r = 36;
        break;
    case 33:
        r = 37;
        break;
    case 34:
        r = 38;
        break;
    case 35:
        r = 39;
        break;
    case 36:
        r = 40;
        break;
    case 37:
        r = 41;
        break;
    case 38:
        r = 42;
        break;
    case 39:
        r = 10;
        break;
    case 40:
        r = 11;
        break;
    case 41:
        r = 12;
        break;
    default:
        r = 0;
        break;
    }
    return r;
}

unsigned int UnitPattern_CheckConds(BattleUnit *unit, unsigned int cond1, int param_3, unsigned int cond2, int param_5,
    unsigned int type, unsigned int value1, unsigned int value2, unsigned int uStackX_0)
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
