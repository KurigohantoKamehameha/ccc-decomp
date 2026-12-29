#include "game/unit_events.h"
#include "game/atk_data_funcs.h"
#include "game/battle_unit_funcs.h"
#include "game/chara_funcs.h"
#include "game/flag_funcs.h"
#include "game/param_funcs.h"

struct Group {
    unsigned int flags[3];
};

struct Tab {
    char p[0x5C];
    int r[7];
};

struct Res {
    int dmg, action;
    BattleUnitView *src;
    int sound, bone, effect, slot, extra;

    Res()
    {
        dmg = 0;
        src = 0;
        action = -1;
        sound = bone = effect = -1;
        slot = 0;
        extra = 0;
    }
};

struct Info {
    bool Hit() const { return isCrit; }

    int Dmg() const { return damage; }

    bool crit;
    int power;
    bool isCrit;
    int damage, mp, reduction;
    float attackMod, defenseMod, critMod;
    bool canCrit;
    float multiplier;
    int damageCut, critBonus;

    Info()
    {
        crit = false;
        power = 0;
        isCrit = false;
        damage = mp = 0;
        reduction = 0;
        attackMod = defenseMod = critMod = 0.0f;
        damageCut = 0;
        canCrit = true;
        multiplier = -1.0f;
        critBonus = 0;
    }
};

struct BattleUnitView : BattleUnit {
    BattleUnitView *Foe() const { return ((BattleUnitView *)foe); }

    int F1124() const { return actionAtk; }

    int F18() const { return kind; }

    Tab *T() const { return ((Tab *)actionTimes); }

    void *F0() const { return actor; }
};

extern "C" {
void Damage_CalcPhysical(void *, void *, Info *);
}

inline bool HasAt(Group *group, int i, int j)
{
    int word, bit;
    Flag_Split(j, &word, &bit);
    return (group[i].flags[word] & (1 << bit)) != 0;
}

inline bool AnyAt(Group *group, int j)
{
    int n = 0;
    for (int i = 0; i < 7; i++)
        if (HasAt(group, i, j))
            n++;
    return n > 0;
}

inline int Rate(Tab *t, int k)
{
    if (k == 1)
        return t->r[1];
    if (k == 2)
        return t->r[2];
    if (k == 3)
        return t->r[3];
    if (k == 4)
        return t->r[4];
    if (k == 5)
        return t->r[5];
    if (k == 6)
        return t->r[6];
    return t->r[0];
}

inline int Scale(int a, int b, int c, bool d)
{
    return Param_AddPercent(a, b, c, d);
}

void BattleUnit_PrepareHit(BattleUnitView *unit, int unused, unsigned char flag, int slot, int kind)
{
    PendingEntry e;
    Res r;
    if (!BattleUnit_FindNextHit(unit, &e)) {
        (*(Res *)&unit->hitDamage) = r;
        return;
    }
    r.src = unit;
    BattleUnitView *foe = unit->Foe();
    if (!foe) {
        (*(Res *)&unit->hitDamage) = r;
        return;
    }
    Info info;
    info.power = AtkData_Get00(unit->F1124());
    info.reduction = flag != 0;
    if (AnyAt(((Group *)foe->effects), 0x18))
        info.crit = true;
    info.critMod = BattleUnit_GetCritMod((Actor *)unit);
    info.attackMod = BattleUnit_GetAttackMod(unit, slot);
    info.defenseMod = BattleUnit_GetDefenseMod(foe);
    info.damageCut = BattleUnit_GetDamageCut((Actor *)foe);
    if (unit->F18() == 0x6F) {
        int m = Chara_GetMaxHp(unit->actor);
        int lost = m - Chara_GetHp(unit->actor);
        info.multiplier = ((float)info.power + (float)(info.power * lost) / (float)m) / 100.0f;
    }
    Damage_CalcPhysical(unit->actor, foe->actor, &info);
    bool hit = info.isCrit;
    int dmg = info.damage;
    int f4 = 4;
    if (flag)
        f4 = -1;
    Tab *TValue = unit->T();
    if (hit) {
        unit->condFlags |= 0x40;
        r.sound = e.first[1];
        r.bone = e.second[1];
        r.effect = e.third[1];
        unit->hitFlags |= 4;
    } else {
        r.sound = e.first[0];
        r.bone = e.second[0];
        r.effect = e.third[0];
    }
    if (flag)
        unit->hitFlags |= 1;
    int rate = Rate(TValue, kind);
    int add = 0;
    if (kind >= 2 && unit->chainRateBonus > 0)
        add = unit->chainRateBonus;
    int z = add;
    dmg = (int)((float)dmg * ((float)(z + rate) / 100.0f));
    if (unit->ailmentFlags & 0x10) {
        int who = 1;
        if (unit->side == 0)
            who = 0;
        dmg = Scale(dmg, who, unit->ailmentValue, false);
    }
    r.dmg = dmg;
    r.action = f4;
    r.slot = slot;
    r.extra = flag ? 0 : e.extra;
    (*(Res *)&unit->hitDamage) = r;
}
