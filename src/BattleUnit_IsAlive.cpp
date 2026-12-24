#include "game/battle_unit.h"
#include "game/battle_unit_funcs.h"
#include "game/chara_funcs.h"

int BattleUnit_IsAlive(BattleUnit *unit)
{
    int ret = 0;
    if (unit != 0) {
        int r0 = Chara_GetHp((Actor *)(*(int *)&unit->actor));
        ret = (0 < r0);
    }
    return ret;
}
