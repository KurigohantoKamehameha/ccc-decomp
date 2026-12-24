#include "game/unit_events.h"
struct BattleUnitView;
struct Group { unsigned int flags[3]; };
struct Tab { char p[0x5C]; int r[7]; };
struct BattleUnitView;
struct Res { int dmg, f4; BattleUnitView *src; int a, b, c, slot, f1C; Res() { dmg = 0; src = 0; f4 = -1; a = b = c = -1; slot = 0; f1C = 0; } };
struct Info { bool Hit() const { return f8; } int Dmg() const { return fC; } bool crit; int f4; bool f8; int fC, f10, f14; float f18, f1C, f20; bool f24; float f28; int f2C, f30; Info() { crit = false; f4 = 0; f8 = false; fC = f10 = 0; f14 = 0; f18 = f1C = f20 = 0.0f; f2C = 0; f24 = true; f28 = -1.0f; f30 = 0; } };
struct BattleUnitView : BattleUnit {
    BattleUnitView *Foe() const { return ((BattleUnitView *)foe); }
    int F1124() const { return actionAtk; }
    int F18() const { return kind; }
    Tab *T() const { return ((Tab *)actionTimes); }
    void *F0() const { return actor; }
};
extern "C" {
void Flag_Split(unsigned, int *, int *);
int BattleUnit_FindNextHit(BattleUnitView *, PendingEntry *);
int AtkData_Get00(int);
float BattleUnit_GetCritMod(BattleUnitView *);
float BattleUnit_GetAttackMod(BattleUnitView *, int);
float BattleUnit_GetDefenseMod(BattleUnitView *);
int BattleUnit_GetDamageCut(BattleUnitView *);
int Chara_GetMaxHp(void *);
int Chara_GetHp(void *);
void Damage_CalcPhysical(void *, void *, Info *);
int Param_AddPercent(int, int, int, bool);
}
inline bool HasAt(Group *g, int i, int j) { int word, bit; Flag_Split(j, &word, &bit); return (g[i].flags[word] & (1 << bit)) != 0; }
inline bool AnyAt(Group *g, int j) { int n = 0; for (int i = 0; i < 7; i++) if (HasAt(g, i, j)) n++; return n > 0; }
inline int Rate(Tab *t, int k) { if (k == 1) return t->r[1]; if (k == 2) return t->r[2]; if (k == 3) return t->r[3]; if (k == 4) return t->r[4]; if (k == 5) return t->r[5]; if (k == 6) return t->r[6]; return t->r[0]; }
inline int Mul(int a, int b, int c, bool d) { return Param_AddPercent(a, b, c, d); }
extern "C" void BattleUnit_PrepareHit(BattleUnitView *unit, int unused, unsigned char flag, int slot, int kind)
{
    PendingEntry e;
    Res r;
    if (!BattleUnit_FindNextHit(unit, &e)) {
        (*(Res *)&unit->fEC) = r;
        return;
    }
    r.src = unit;
    BattleUnitView *foe = unit->Foe();
    if (!foe) {
        (*(Res *)&unit->fEC) = r;
        return;
    }
    Info info;
    info.f4 = AtkData_Get00(unit->F1124());
    info.f14 = flag != 0;
    if (AnyAt(((Group *)foe->effects), 0x18))
        info.crit = true;
    info.f20 = BattleUnit_GetCritMod(unit);
    info.f18 = BattleUnit_GetAttackMod(unit, slot);
    info.f1C = BattleUnit_GetDefenseMod(foe);
    info.f2C = BattleUnit_GetDamageCut(foe);
    if (unit->F18() == 0x6F) {
        int m = Chara_GetMaxHp(unit->actor);
        int lost = m - Chara_GetHp(unit->actor);
        info.f28 = ((float)info.f4 + (float)(info.f4 * lost) / (float)m) / 100.0f;
    }
    Damage_CalcPhysical(unit->actor, foe->actor, &info);
    bool hit = info.f8;
    int dmg = info.fC;
    int f4 = 4;
    if (flag)
        f4 = -1;
    Tab *TValue = unit->T();
    if (hit) {
        unit->condFlags |= 0x40;
        r.a = e.first[1];
        r.b = e.second[1];
        r.c = e.third[1];
        unit->hitFlags |= 4;
    } else {
        r.a = e.first[0];
        r.b = e.second[0];
        r.c = e.third[0];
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
        dmg = Mul(dmg, who, unit->ailmentValue, false);
    }
    r.dmg = dmg;
    r.f4 = f4;
    r.slot = slot;
    r.f1C = flag ? 0 : e.extra;
    (*(Res *)&unit->fEC) = r;
}
