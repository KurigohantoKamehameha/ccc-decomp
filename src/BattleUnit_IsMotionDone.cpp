#include "game/battle_unit.h"
#include "game/battle_unit_funcs.h"
#include "game/model_funcs.h"

int BattleUnit_IsMotionDone(BattleUnit *unit)
{
    int ret = 1;
    if (!(unit->actor == 0)) {
        int r0 = Model_IsMotionDone((Model *)((char *)unit->actor + 1008));
        ret = r0;
    }
    return ret;
}
