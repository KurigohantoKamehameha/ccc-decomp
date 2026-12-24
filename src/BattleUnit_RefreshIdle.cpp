#include "game/battle_unit.h"

extern "C" {
int BattleUnit_IsHealthy(BattleUnit *);
void BattleUnit_StartAction(BattleUnit *, int);

void BattleUnit_RefreshIdle(BattleUnit *unit)
{
    int r = 0;
    if (unit->motionId == 1001 && BattleUnit_IsHealthy(unit) == 0)
        r = 1;
    else if (unit->motionId == 1002 && BattleUnit_IsHealthy(unit) != 0)
        r = 1;
    if (r)
        BattleUnit_StartAction(unit, 0);
}
}
