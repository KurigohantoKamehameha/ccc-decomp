#include "game/battle_unit.h"
#include "game/battle_unit_funcs.h"
#include "game/chara_funcs.h"

int BattleUnit_IsDead(BattleUnit *unit)
{
    int ret = 0;
    int r0 = Chara_GetHp(unit->actor);
    if (!(r0 > 0)) {
        if (!(unit->downed != 0)) {
            ret = 1;
        }
    }
    return ret;
}
