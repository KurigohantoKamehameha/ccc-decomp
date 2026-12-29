#include "game/battle.h"
#include "game/battle_unit_funcs.h"
#include "game/chara_funcs.h"
#include "game/flag_funcs.h"

struct BattleUnitView : BattleUnit {
    bool AnyF(int k) const { return Cnt(k) > 0; }

    bool A(int m) const { return (ailmentFlags & m) != 0; }

    bool B(int i) const { return (statusMask & (1 << i)) != 0; }

    int Cnt(int k) const;
};

inline bool Get(const EffectGroup *group, int q, int r)
{
    return (group->flags[q] & (1 << r)) != 0;
}

inline bool K1(const BattleUnitView *unit, int n, int k)
{
    int q, r;
    Flag_Split(k, &q, &r);
    return Get(&unit->effects[n], q, r);
}

inline int BattleUnitView::Cnt(int k) const
{
    int n = 0;
    for (int i = 0; i < 7; i++)
        if (K1(this, i, k))
            n++;
    return n;
}

bool BattleUnit_HasEffectOp(BattleUnitView *unit, int kind)
{
    bool r = 0;
    if (!(kind > 0 || kind < 58) || !Chara_GetKind(unit->actor))
        return 0;
    switch (kind) {
    case 1:
        r = unit->A(1);
        break;
    case 2:
        r = unit->A(2);
        break;
    case 3:
        r = unit->A(4);
        break;
    case 4:
        r = unit->A(8);
        break;
    case 47:
        r = unit->A(0x20);
        break;
    case 52:
        r = unit->A(0x40);
        break;
    case 5:
        r = unit->B(0);
        break;
    case 6:
        r = unit->B(1);
        break;
    case 7:
        r = unit->B(2);
        break;
    case 8:
        r = unit->B(3);
        break;
    case 9:
        r = unit->stunTurns > 0;
        break;
    case 10:
        break;
    case 11:
        r = unit->AnyF(0);
        break;
    case 12:
        r = unit->AnyF(1);
        break;
    case 13:
        r = unit->AnyF(2);
        break;
    case 14:
        r = unit->AnyF(3);
        break;
    case 15:
        r = unit->AnyF(4);
        break;
    case 20:
        r = unit->AnyF(9);
        break;
    case 21:
        r = unit->AnyF(10);
        break;
    case 23:
        r = unit->AnyF(12);
        break;
    case 24:
        r = unit->AnyF(13);
        break;
    case 25:
        r = unit->AnyF(14);
        break;
    case 26:
        r = unit->AnyF(15);
        break;
    case 27:
        r = unit->AnyF(16);
        break;
    case 39:
        r = unit->AnyF(17);
        break;
    case 28:
        break;
    case 29:
        r = unit->AnyF(19);
        break;
    case 30:
        r = unit->AnyF(20);
        break;
    case 31:
        r = unit->AnyF(21);
        break;
    case 32:
        r = unit->AnyF(22);
        break;
    case 33:
        r = unit->AnyF(23);
        break;
    case 34:
        r = unit->AnyF(24);
        break;
    case 35:
        r = unit->AnyF(25);
        break;
    case 36:
        r = unit->AnyF(26);
        break;
    case 37:
        r = unit->AnyF(27);
        break;
    case 38:
        r = unit->AnyF(28);
        break;
    case 49:
        r = unit->AnyF(30);
        break;
    case 51:
        r = unit->AnyF(31);
        break;
    case 53:
        r = unit->AnyF(32);
        break;
    case 56:
        r = unit->AnyF(33);
        break;
    case 50:
        r = unit->AnyF(34);
        break;
    case 16:
        r = unit->AnyF(5);
        break;
    case 17:
        r = unit->AnyF(6);
        break;
    case 18:
        r = unit->AnyF(7);
        break;
    case 19:
        r = unit->AnyF(8);
        break;
    case 22:
        r = unit->AnyF(11);
        break;
    }
    return r;
}
