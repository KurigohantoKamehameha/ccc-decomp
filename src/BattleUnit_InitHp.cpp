#include "game/battle_unit.h"

extern "C" int Chara_GetScaledMaxHp(int, int);
extern "C" int Chara_SetMaxHp(int, int);
extern "C" int Chara_FillHp(int, int, int);

extern "C" int BattleUnit_InitHp(BattleUnit *unit)
{
    int r0 = Chara_GetScaledMaxHp((*(int *)&unit->actor), 0);
    Chara_SetMaxHp((*(int *)&unit->actor), r0);
    int r2 = Chara_FillHp((*(int *)&unit->actor), 0, 0);
    return r2;
}
