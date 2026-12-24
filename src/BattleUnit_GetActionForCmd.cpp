#include "game/battle_unit.h"

extern "C" {
extern int BattleUnit_HasAtk(BattleUnit *, int);

int BattleUnit_GetActionForCmd(BattleUnit *unit, int command, int variant)
{
    int result = -1;
    switch (command) {
    case 1:
        result = 8;
        break;
    case 2:
        if (variant == 1 && BattleUnit_HasAtk(unit, 1))
            result = 13;
        else if (variant == 2 && BattleUnit_HasAtk(unit, 2))
            result = 14;
        else if (unit->state == 12 && BattleUnit_HasAtk(unit, 1))
            result = 13;
        else if (unit->state == 13 && BattleUnit_HasAtk(unit, 2))
            result = 14;
        else if (BattleUnit_HasAtk(unit, 0))
            result = 12;
        break;
    case 3:
        if (variant == 1 && BattleUnit_HasAtk(unit, 9))
            result = 16;
        else if (variant == 2 && BattleUnit_HasAtk(unit, 10))
            result = 17;
        else if (unit->state == 15 && BattleUnit_HasAtk(unit, 9))
            result = 16;
        else if (unit->state == 16 && BattleUnit_HasAtk(unit, 10))
            result = 17;
        else if (BattleUnit_HasAtk(unit, 8))
            result = 15;
        break;
    case 21:
        result = 20;
        break;
    case 22:
        result = 21;
        break;
    case 23:
        result = 22;
        break;
    case 24:
        result = 23;
        break;
    case 25:
        result = 24;
        break;
    case 26:
        result = 25;
        break;
    case 27:
        result = 26;
        break;
    case 28:
        result = 27;
        break;
    case 29:
        result = 28;
        break;
    case 30:
        result = 29;
        break;
    case 31:
        result = 30;
        break;
    case 32:
        result = 31;
        break;
    default:
        result = -1;
        break;
    }
    return result;
}
}
