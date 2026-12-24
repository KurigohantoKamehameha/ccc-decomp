#include "game/battle_unit.h"

extern "C" int Chara_GetHp(int);

extern "C" int BattleUnit_IsAlive(BattleUnit *unit)
{
    int ret = 0;
    if (unit != 0) {
        int r0 = Chara_GetHp((*(int *)&unit->actor));
        ret = (0 < r0);
    }
    return ret;
}
