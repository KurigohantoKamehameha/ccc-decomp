#include "game/battle_unit_funcs.h"
#include "game/unit_pattern_funcs.h"

int UnitPattern_IsCommandAllowed(int arg0, int arg1)
{
    return 1;
}

#define PRIORITY(id, value)                                                                                            \
    case id:                                                                                                           \
        priority = value;                                                                                              \
        break

int UnitPattern_GetPriority(int kind)
{
    int priority;
    switch (kind) {
        PRIORITY(1, 1);
        PRIORITY(2, 2);
        PRIORITY(3, 3);
        PRIORITY(4, 4);
        PRIORITY(5, 5);
        PRIORITY(6, 6);
        PRIORITY(7, 7);
        PRIORITY(8, 8);
        PRIORITY(9, 9);
        PRIORITY(10, 13);
        PRIORITY(11, 14);
        PRIORITY(12, 15);
        PRIORITY(13, 16);
        PRIORITY(14, 17);
        PRIORITY(15, 18);
        PRIORITY(16, 19);
        PRIORITY(17, 20);
        PRIORITY(18, 21);
        PRIORITY(19, 22);
        PRIORITY(20, 23);
        PRIORITY(21, 24);
        PRIORITY(22, 25);
        PRIORITY(23, 26);
        PRIORITY(24, 27);
        PRIORITY(25, 28);
        PRIORITY(26, 29);
        PRIORITY(27, 30);
        PRIORITY(28, 31);
        PRIORITY(29, 32);
        PRIORITY(30, 34);
        PRIORITY(31, 35);
        PRIORITY(32, 36);
        PRIORITY(33, 37);
        PRIORITY(34, 38);
        PRIORITY(35, 39);
        PRIORITY(36, 40);
        PRIORITY(37, 41);
        PRIORITY(38, 42);
        PRIORITY(39, 10);
        PRIORITY(40, 11);
        PRIORITY(41, 12);
    default:
        priority = 0;
        break;
    }
    return priority;
}

unsigned int UnitPattern_CheckConds(BattleUnit *unit, unsigned int cond1, int param_3, unsigned int cond2, int param_5,
    unsigned int type, unsigned int value1, unsigned int value2, unsigned int uStackX_0)
{
    int iVar1;
    int iVar2;
    int iVar3;
    unsigned int uVar4;

    iVar1 = BattleUnit_CheckPatternCond((BattleUnit *)((unsigned int *)unit), cond1, value1);
    iVar2 = BattleUnit_CheckPatternCond((BattleUnit *)((unsigned int *)unit), cond2, value2);
    iVar3 = BattleUnit_CheckPatternCond((BattleUnit *)((unsigned int *)unit), type, uStackX_0);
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
