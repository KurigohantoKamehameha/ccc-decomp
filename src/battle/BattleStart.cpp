#include "game/field_funcs.h"
#include "game/battle_param.h"
#include "game/battle_start_funcs.h"

void BattleStart_SetFlags(int a)
{
    BattleParam t = Field_GetBattleParam();
    switch (a) {
    case 1:
        t.flags |= 8;
        break;
    case 2:
        t.flags |= BATTLE_UNLOCKS_HOUGU;
        break;
    case 3:
        t.flags |= 8 | BATTLE_AUTO;
        break;
    }
    Field_SetBattleParam(&t);
}

void BattleStart_SetParam(int a)
{
    BattleParam t = Field_GetBattleParam();
    t.turnLimit = a;
    Field_SetBattleParam(&t);
}
