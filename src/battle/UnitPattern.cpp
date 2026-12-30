#include "game/battle_unit_funcs.h"
#include "game/unit_pattern_funcs.h"

int UnitPattern_IsCommandAllowed(int unused, int unused2)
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

int UnitPattern_CheckConds(
    BattleUnit *unit, int cond1, int join1, int cond2, int join2, int cond3, int value1, int value2, int value3)
{
    int first = BattleUnit_CheckPatternCond(unit, cond1, value1);
    int second = BattleUnit_CheckPatternCond(unit, cond2, value2);
    int third = BattleUnit_CheckPatternCond(unit, cond3, value3);
    int met = 0;
    if (join1 == 0) {
        if (first || second) {
            if (join2 == 0)
                met = 1;
            else if (join2 == 1 && third)
                met = 1;
        }
    } else if (join1 == 1 && first && second) {
        if (join2 == 0)
            met = 1;
        else if (join2 == 1 && third)
            met = 1;
    }
    return met;
}
