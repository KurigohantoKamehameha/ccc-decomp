#include "game/battle_param.h"
#include "game/battle_start_funcs.h"

extern "C" {
void Field_GetBattleParam(BattleParam *);
void Field_SetBattleParam(BattleParam *);
}

void BattleStart_SetFlags(int a)
{
    BattleParam t, u;
    Field_GetBattleParam(&u);
    t = u;
    switch (a) {
    case 1:
        t.flags |= 8;
        break;
    case 2:
        t.flags |= 0x2000;
        break;
    case 3:
        t.flags |= 0x48;
        break;
    }
    Field_SetBattleParam(&t);
}

void BattleStart_SetParam(int a)
{
    BattleParam t, u;
    Field_GetBattleParam(&u);
    t = u;
    t.turnLimit = a;
    Field_SetBattleParam(&t);
}
