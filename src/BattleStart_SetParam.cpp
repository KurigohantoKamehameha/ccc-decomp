#include "game/battle_param.h"
#include "game/battle_start_funcs.h"

extern "C" {
void Field_GetBattleParam(BattleParam *);
void Field_SetBattleParam(BattleParam *);

void BattleStart_SetParam(int a)
{
    BattleParam t, u;
    Field_GetBattleParam(&u);
    t = u;
    t.turnLimit = a;
    Field_SetBattleParam(&t);
}
}
