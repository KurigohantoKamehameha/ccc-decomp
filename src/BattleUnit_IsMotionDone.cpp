#include "game/battle_unit.h"

extern "C" int Model_IsMotionDone(void *);

extern "C" int BattleUnit_IsMotionDone(BattleUnit *unit)
{
    int ret = 1;
    if (!(unit->actor == 0)) {
        int r0 = Model_IsMotionDone(((char *)unit->actor + 1008));
        ret = r0;
    }
    return ret;
}
