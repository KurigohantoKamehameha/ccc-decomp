#include "game/battle.h"
#include "game/battle_funcs.h"
#include "game/battle_unit_funcs.h"

int BattleUnit_StartSlow(BattleUnit *unit, int slowFrames, int slowRate, int p3)
{
    if (slowFrames <= 0) {
        return 0;
    }
    int r0 = BattleUnit_CheckCond(unit, p3);
    if (r0 != 0) {
        Battle *r1 = Battle_Get();
        if (r1 == 0) {
            return r0;
        }
        r1->slowFrames = slowFrames;
        r1->timeFlags = (r1->timeFlags | 2);
        r1->slowRate = slowRate;
        return r0;
    }
    return r0;
}
