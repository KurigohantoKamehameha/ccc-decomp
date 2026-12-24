#include "game/battle.h"

extern "C" int BattleUnit_CheckCond(int, int);

extern "C" int BattleUnit_StartFreeze(BattleUnit *unit, int freezeFrames, int p2)
{
    if (freezeFrames <= 0) {
        return 0;
    }
    Battle *r0 = Battle_Get();
    if (r0 == 0) {
        return 0;
    }
    int r1 = BattleUnit_CheckCond((int)unit, p2);
    if (r1 != 0) {
        r0->freezeFrames = freezeFrames;
        r0->timeFlags = (r0->timeFlags | 1);
        return r1;
    }
    return r1;
}
