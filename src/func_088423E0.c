#include "game/battle_unit.h"

extern int func_08840100(int);
extern int func_08841B2C(BattleUnit *);

int func_088423E0(BattleUnit *unit)
{
    int result = 1;
    if (unit->f10C) {
        result = (unit->f10C & 4) != 0;
    } else {
        switch (unit->state) {
        case 6: {
            int allowed = 0;
            if (func_08840100(unit->f9C)) {
                allowed = 1;
                if (unit->f11C == 1) allowed = unit->f110 == 0;
            }
            result = allowed;
            break;
        }
        case 8:
        case 34:
            if (!func_08840100(unit->f9C)) result = 0;
            break;
        default:
            if (!func_08841B2C(unit)) result = 0;
            break;
        }
    }
    return result;
}
