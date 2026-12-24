#include "game/battle_unit.h"

extern "C" int Chara_GetHp(int);

extern "C" int BattleUnit_IsDead(BattleUnit *unit)
{
    int ret = 0;
    int r0 = Chara_GetHp(((int)unit->actor));
    if (!(r0 > 0)) {
        if (!(unit->downed != 0)) {
            ret = 1;
        }
    }
    return ret;
}
