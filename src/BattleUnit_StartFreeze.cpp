#include "game/battle.h"
#include "game/battle_funcs.h"
#include "game/battle_unit_funcs.h"

int BattleUnit_StartFreeze(BattleUnit *unit, int freezeFrames, int p2)
{
    if (freezeFrames <= 0) {
        return 0;
    }
    Battle *r0 = Battle_Get();
    if (r0 == 0) {
        return 0;
    }
    int r1 = BattleUnit_CheckCond(unit, p2);
    if (r1 != 0) {
        r0->freezeFrames = freezeFrames;
        r0->timeFlags = (r0->timeFlags | 1);
        return r1;
    }
    return r1;
}
