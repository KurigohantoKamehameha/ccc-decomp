#include "game/battle_unit.h"
#include "game/battle.h"
extern "C" {
int Battle_CanUseHougu(int);
int Chara_GetKind(int);
int func_08821E40(int);
int UnitPattern_CheckConds(BattleUnit *, int, int, int, int, int, int, int, int);
int Battle_GetInfoRank(Battle *, int, int, int);
}

inline BattleUnit *At(BattleUnit **u, int i)
{
    if (i < 0 || i >= 4)
        return 0;
    return u[i];
}

inline int CanUse(BattleUnit *u)
{
    int ok = 0;
    if (Chara_GetKind(((int)u->actor)) == 1 && !func_08821E40(u->kind))
        ok = UnitPattern_CheckConds(u, u->houguCond1, u->houguJoin1, u->houguCond2, u->houguJoin2, u->houguCond3,
            u->houguValue1, u->houguValue2, u->houguValue3);
    return ok & 0xFF;
}

inline int Check(Battle *b, int i)
{
    unsigned char r = 0;
    BattleUnit *u = At(b->units, i);
    if (CanUse(u) && Battle_GetInfoRank(b, i, 4, 1) >= 3)
        r = 1;
    return r & 0xFF;
}

inline int Ck(Battle *b, int i)
{
    int z = 0;
    if (b->flags & 0x40) {
    } else {
        int r;
        if (i == 0)
            r = Battle_CanUseHougu(i);
        else
            r = Check(b, i);
        z = r;
    }
    return z;
}

extern "C" int Battle_CanUnitUseHougu(int index)
{
    Battle *b = Battle_Get();
    if (!b)
        return 0;
    return Ck(b, index);
}
