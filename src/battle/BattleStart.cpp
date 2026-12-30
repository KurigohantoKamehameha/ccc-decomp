#include "game/field_funcs.h"
#include "game/battle_param.h"
#include "game/battle_start_funcs.h"

void BattleStart_SetFlags(int a)
{
    BattleParam battleParam = Field_GetBattleParam();
    switch (a) {
    case 1:
        battleParam.flags |= 8;
        break;
    case 2:
        battleParam.flags |= BATTLE_UNLOCKS_HOUGU;
        break;
    case 3:
        battleParam.flags |= 8 | BATTLE_AUTO;
        break;
    }
    Field_SetBattleParam(&battleParam);
}

void BattleStart_SetParam(int turnLimit)
{
    BattleParam battleParam = Field_GetBattleParam();
    battleParam.turnLimit = turnLimit;
    Field_SetBattleParam(&battleParam);
}
