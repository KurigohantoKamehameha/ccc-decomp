#include "game/battle_unit.h"

extern int BattleMotion_IsLoop(int);
extern int BattleUnit_IsStateDone(BattleUnit *);

int BattleUnit_IsActionDone(BattleUnit *unit)
{
    int result = 1;
    if (unit->f10C) {
        result = (unit->f10C & 4) != 0;
    } else {
        switch (unit->state) {
        case 6: {
            int allowed = 0;
            if (BattleMotion_IsLoop(unit->f9C)) {
                allowed = 1;
                if (unit->f11C == 1) allowed = unit->f110 == 0;
            }
            result = allowed;
            break;
        }
        case 8:
        case 34:
            if (!BattleMotion_IsLoop(unit->f9C)) result = 0;
            break;
        default:
            if (!BattleUnit_IsStateDone(unit)) result = 0;
            break;
        }
    }
    return result;
}
