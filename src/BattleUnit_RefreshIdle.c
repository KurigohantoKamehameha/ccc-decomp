#include "game/battle_unit.h"

int BattleUnit_IsHealthy(BattleUnit *);
void BattleUnit_StartAction(BattleUnit *, int);
void BattleUnit_RefreshIdle(BattleUnit *o)
{
    int r = 0;
    if (o->motionId == 1001 && BattleUnit_IsHealthy(o) == 0)
        r = 1;
    else if (o->motionId == 1002 && BattleUnit_IsHealthy(o) != 0)
        r = 1;
    if (r)
        BattleUnit_StartAction(o, 0);
}
