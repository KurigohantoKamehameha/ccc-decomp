#include "game/battle.h"
#include "game/battle_unit_funcs.h"
#include "game/chara_funcs.h"
#include "game/flag_funcs.h"

inline bool Get(const EffectGroup *group, int q, int r)
{
    return (group->flags[q] & (1 << r)) != 0;
}

inline bool K1(const BattleUnit *unit, int n, int k)
{
    int q, r;
    Flag_Split(k, &q, &r);
    return Get(&unit->effects[n], q, r);
}

inline int Cnt(const BattleUnit *self, int k)
{
    int n = 0;
    for (int i = 0; i < 7; i++)
        if (K1(self, i, k))
            n++;
    return n;
}

inline bool AnyF(const BattleUnit *self, int k)
{
    return Cnt(self, k) > 0;
}

bool BattleUnit_HasEffectOp(BattleUnit *unit, int kind)
{
    bool r = 0;
    if (!(kind > 0 || kind < 58) || !Chara_GetKind(unit->actor))
        return 0;
    switch (kind) {
    case 1:
        r = unit->HasAilment(1);
        break;
    case 2:
        r = unit->HasAilment(2);
        break;
    case 3:
        r = unit->HasAilment(4);
        break;
    case 4:
        r = unit->HasAilment(8);
        break;
    case 47:
        r = unit->HasAilment(0x20);
        break;
    case 52:
        r = unit->HasAilment(0x40);
        break;
    case 5:
        r = unit->HasStatus(0);
        break;
    case 6:
        r = unit->HasStatus(1);
        break;
    case 7:
        r = unit->HasStatus(2);
        break;
    case 8:
        r = unit->HasStatus(3);
        break;
    case 9:
        r = unit->stunTurns > 0;
        break;
    case 10:
        break;
    case 11:
        r = AnyF(unit, 0);
        break;
    case 12:
        r = AnyF(unit, 1);
        break;
    case 13:
        r = AnyF(unit, 2);
        break;
    case 14:
        r = AnyF(unit, 3);
        break;
    case 15:
        r = AnyF(unit, 4);
        break;
    case 20:
        r = AnyF(unit, 9);
        break;
    case 21:
        r = AnyF(unit, 10);
        break;
    case 23:
        r = AnyF(unit, 12);
        break;
    case 24:
        r = AnyF(unit, 13);
        break;
    case 25:
        r = AnyF(unit, 14);
        break;
    case 26:
        r = AnyF(unit, 15);
        break;
    case 27:
        r = AnyF(unit, 16);
        break;
    case 39:
        r = AnyF(unit, 17);
        break;
    case 28:
        break;
    case 29:
        r = AnyF(unit, 19);
        break;
    case 30:
        r = AnyF(unit, 20);
        break;
    case 31:
        r = AnyF(unit, 21);
        break;
    case 32:
        r = AnyF(unit, 22);
        break;
    case 33:
        r = AnyF(unit, 23);
        break;
    case 34:
        r = AnyF(unit, 24);
        break;
    case 35:
        r = AnyF(unit, 25);
        break;
    case 36:
        r = AnyF(unit, 26);
        break;
    case 37:
        r = AnyF(unit, 27);
        break;
    case 38:
        r = AnyF(unit, 28);
        break;
    case 49:
        r = AnyF(unit, 30);
        break;
    case 51:
        r = AnyF(unit, 31);
        break;
    case 53:
        r = AnyF(unit, 32);
        break;
    case 56:
        r = AnyF(unit, 33);
        break;
    case 50:
        r = AnyF(unit, 34);
        break;
    case 16:
        r = AnyF(unit, 5);
        break;
    case 17:
        r = AnyF(unit, 6);
        break;
    case 18:
        r = AnyF(unit, 7);
        break;
    case 19:
        r = AnyF(unit, 8);
        break;
    case 22:
        r = AnyF(unit, 11);
        break;
    }
    return r;
}
