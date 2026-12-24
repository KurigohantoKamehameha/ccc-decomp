#include "game/battle_unit.h"
#include "game/battle_unit_funcs.h"
#include "game/chara_funcs.h"

void BattleUnit_InitHp(BattleUnit *unit)
{
    int r0 = Chara_GetScaledMaxHp((Actor *)(*(int *)&unit->actor), 0);
    Chara_SetMaxHp((Actor *)(*(int *)&unit->actor), r0);
    Chara_FillHp((Actor *)(*(int *)&unit->actor), 0, 0);
}
