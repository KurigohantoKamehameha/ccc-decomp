#include "game/battle_unit.h"
#include "game/battle_motion_funcs.h"
#include "game/battle_unit_funcs.h"

extern "C" {
int BattleUnit_IsActionDone(BattleUnit *unit)
{
    int result = 1;
    if (unit->actionFlags) {
        result = (unit->actionFlags & 4) != 0;
    } else {
        switch (unit->state) {
        case 6: {
            int allowed = 0;
            if (BattleMotion_IsLoop(unit->motionId)) {
                allowed = 1;
                if (unit->fadeKind == 1)
                    allowed = unit->fadeFlags == 0;
            }
            result = allowed;
            break;
        }
        case 8:
        case 34:
            if (!BattleMotion_IsLoop(unit->motionId))
                result = 0;
            break;
        default:
            if (!BattleUnit_IsStateDone(unit))
                result = 0;
            break;
        }
    }
    return result;
}
}
