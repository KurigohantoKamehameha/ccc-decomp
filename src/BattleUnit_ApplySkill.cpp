#include "game/battle.h"
#include "game/vec_copy.h"
#include "game/battle_unit.h"

inline Pos3W V0()
{
    Pos3W z;
    z.z = z.y = z.x = 0.0f;
    return z;
}
struct Unit;

struct R {
    int frame;
    Unit *source;
    int sound, bone, effect, addsEffect, action;
    Pos3W v;
    unsigned char applies, mode;

    R(const R &o)
        : frame(o.frame), source(o.source), sound(o.sound), bone(o.bone), effect(o.effect), addsEffect(o.addsEffect),
          action(o.action), v(o.v), applies(o.applies), mode(o.mode)
    {
    }

    R()
    {
        action = -1;
        addsEffect = -1;
        frame = -1;
        source = 0;
        v = V0();
        applies = 1;
        mode = 0;
    }
};

struct Fg {
    int v[7][3];
};

struct Q {
    char _0[0xDC];
    int results[6];
    int startHp;
    int r[5];
};

inline int Min(const int &v, const int &hi)
{
    int r = v;
    if (hi < v)
        r = hi;
    return r;
}

inline int Clamp(const int &v, const int &lo, const int &hi)
{
    int r = lo;
    if (!(v < lo)) {
        r = hi;
        if (!(r < v))
            r = v;
    }
    return r;
}

struct Unit {
    int actor;
    Unit *foe;
    char pad8[0xC];
    int side;
    char pad18[0x38];
    int state;
    char pad54[0xE8];
    int turnDamage;
    int ailmentFlags;
    char pad144[0x4];
    int ailmentTurns;
    char pad14C[0x4];
    int ailmentStacks;
    char pad154[0x2C];
    Fg effects;
    int a1D4[7][35], a5A8[7][35], a97C[7][35], aD50[7][35];
    char pad1124[0x18];
    int reactFlags;
    char pad1140[0x4];
    int chargeLevel;
    char pad1148[0x108];
    int damageTotal;
    int hitFlags;
    void Clear(int i, int j);

    void AddDamage(const int &v)
    {
        damageTotal += v;
        turnDamage += v;
    }

    void AddGauge(int v)
    {
        damageTotal += v;
        hitFlags |= 0x20000;
    }

    void Mark(int m) { hitFlags |= m; }

    void AddCombo(int v)
    {
        if (chargeLevel < 10) {
            chargeLevel += v;
            chargeLevel = Clamp(chargeLevel, 0, 6);
        }
    }

    void GrowStack()
    {
        if (ailmentStacks <= 0)
            ailmentStacks = 1;
        ailmentStacks += ailmentStacks;
        ailmentTurns++;
    }

    bool Is(int m) const { return (hitFlags & m) != 0; }
};

struct Sides {
    Q q[2];

    int Get(int i, int j) const { return q[i].results[j]; }

    int F4(int i) const { return q[i].startHp; }
};

extern "C" {
int SkillData_Get04(int);
int SkillData_Get0E(int);
int SkillData_Get10(int);
int SkillData_Get12(int);
int SkillData_Get14(int);
int SkillData_Get1E(int);
int SkillData_Get20(int);
int SkillData_Get22(int);
int SkillData_Get24(int);
float BattleUnit_GetMagicAttackMod(Unit *);
float BattleUnit_GetMagicDefenseMod(Unit *);
float BattleUnit_GetAttackMod(Unit *, int);
float BattleUnit_GetDefenseMod(Unit *);
float BattleUnit_GetCritMod(Unit *);
int BattleUnit_GetDamageCut(Unit *);
int Chara_GetMagic(int);
int Chara_GetMaxHp(int);
int Chara_GetHp(int);
void Flag_Split(int, int *, int *);
unsigned char Skill_Apply(int, int, SkillParams *, int *);
void Chara_AddHp(int, int);
void BattleHud_ShowRecovery(struct BattleHud *, int, int, int, int, int, int, int);
int BattleUnit_StealBuffs(Unit *, Unit *);
int BattleUnit_ApplyCure(Unit *, int, int);
void BattleHud_ShowDamage(struct BattleHud *, int, int, int, int, int, int);
void BattleUnit_TryAddEffect(Unit *, int, int, int, int, int, int, int, bool);
void BattleUnit_ReactToHit(Unit *);
void BattleUnit_StartHitEffect(Unit *, R);
int Skill_GetMpCost(int, int, int);
void Chara_AddMp(int, int);
void BattleUnit_PlayHitEffect(Unit *);
}

inline bool Bt(const int (*f)[3], int i, int n)
{
    int w, k;
    Flag_Split(n, &w, &k);
    return (f[i][w] & (1 << k)) != 0;
}

inline bool Any(Unit *u, int f)
{
    int n = 0;
    for (int i = 0; i < 7; i++)
        if (Bt(u->effects.v, i, f))
            n++;
    return n > 0;
}

inline void Unit::Clear(int i, int j)
{
    int w, k;
    Flag_Split(j, &w, &k);
    effects.v[i][w] &= ~(1 << k);
    aD50[i][j] = 0;
    a97C[i][j] = 0;
    a5A8[i][j] = 0;
    a1D4[i][j] = 0;
}

inline bool Has(int f, int m)
{
    return (f & m) != 0;
}

inline void SetCrit(SkillParams *p, const Unit *t)
{
    p->reduction = t->state == 8 ? 2 : 0;
}

extern "C" void BattleUnit_ApplySkill(BattleUnit *unit, BattleUnit *target, R r, SkillParams a)
{
    SetCrit(&a, (Unit *)target);
    bool b0 = false;
    if (SkillData_Get04(a.id) == 3)
        b0 = true;
    else if (a.id == 0x160)
        b0 = true;
    int kind = SkillData_Get0E(a.id);
    bool b2 = false;
    if (kind == 0x18) {
        a.preview = 0;
        a.reduction = 0;
        b2 = true;
    }
    if (r.applies) {
        int x = ((Unit *)unit)->actor, y = ((Unit *)target)->actor;
        a.magicAttackMod = BattleUnit_GetMagicAttackMod((Unit *)unit);
        a.magicDefenseMod = BattleUnit_GetMagicDefenseMod((Unit *)target);
        a.attackMod = BattleUnit_GetAttackMod((Unit *)unit, 0);
        a.defenseMod = BattleUnit_GetDefenseMod((Unit *)target);
        a.critMod = BattleUnit_GetCritMod((Unit *)unit);
        a.targetCritMod = BattleUnit_GetCritMod((Unit *)target);
        a.damageCut = BattleUnit_GetDamageCut((Unit *)target);
        int k24 = SkillData_Get24(a.id);
        bool b1 = false;
        if (kind == 0xF || kind == 0x20) {
            int p = SkillData_Get10(a.id);
            int q = Chara_GetMagic(((Unit *)unit)->actor);
            float c = ((Unit *)unit)->chargeLevel < 7 ? (float)Min(((Unit *)unit)->chargeLevel, 5) : 10.0f;
            a.multiplier = (float)p * (c * ((float)q / 255.0f * 15.0f + 5.0f) + 100.0f) / 100.0f / 100.0f;
        } else if (kind == 0x10) {
            int p = SkillData_Get10(a.id);
            int sd = ((Unit *)unit)->side;
            int sum = 0;
            if (sd == 0 || sd == 1) {
                Battle *b = Battle_Get();
                if (b) {
                    for (int j = 0; j < b->actionIdx; j++)
                        sum += ((Sides *)b->side)->Get(sd, j);
                }
            }
            a.multiplier = ((float)p + (float)(p * sum) / 10.0f) / 100.0f;
        } else if (kind == 0x13) {
            int p = SkillData_Get10(a.id);
            int mx = Chara_GetMaxHp(((Unit *)unit)->actor);
            int hp = Chara_GetHp(((Unit *)unit)->actor);
            a.multiplier = (float)(p + p * (mx - hp) / mx) / 100.0f;
        } else if (kind == 0x14) {
            Battle *b = Battle_Get();
            if (b)
                a.startHp = ((Sides *)b->side)->F4(((Unit *)target)->side);
        } else if (kind == 0x18) {
            ((Unit *)unit)->Mark(0x10);
            ((Unit *)target)->Clear(0, 0x14);
        } else if (kind == 0x1C) {
            int p = SkillData_Get10(a.id);
            ((Unit *)unit)->AddCombo(p);
        }
        if (kind == 0x14 || kind == 0x15 || kind == 0x18 || kind == 0x1E || kind == 0x1F || kind == 0x20 ||
            kind == 0x21) {
            if (a.reduction) {
                a.reduction = 0;
                b1 = true;
            }
        }
        unsigned char ok = Skill_Apply(x, y, &a, &kind);
        if (kind == 0x25 && a.hp > 0) {
            int h = (int)(float)a.hp;
            Chara_AddHp(x, h);
            Battle *b = Battle_Get();
            if (b)
                BattleHud_ShowRecovery(b->hud, ((Unit *)unit)->side, h, -1, 0xC, 0, 0, 0);
        }
        if (kind == 0x26) {
            if (BattleUnit_StealBuffs((Unit *)target, (Unit *)unit))
                ((Unit *)unit)->Mark(0x4000);
        } else if (kind == 0x27)
            k24 = 2;
        if (BattleUnit_ApplyCure((Unit *)target, kind, k24)) {
            if (kind == 0x27)
                ((Unit *)unit)->Mark(0x4000);
            else {
                int side = 0;
                if (((Unit *)target)->side == 0 || ((Unit *)target)->side == 2)
                    side = 1;
                Battle *b = Battle_Get();
                if (b)
                    BattleHud_ShowDamage(b->hud, side, -1, 0xC, 0, 0, 0x4000);
            }
        }
        if (r.addsEffect) {
            int c1 = SkillData_Get12(a.id), c2 = SkillData_Get14(a.id), c3 = SkillData_Get1E(a.id),
                c4 = SkillData_Get20(a.id), c5 = SkillData_Get22(a.id);
            BattleUnit_TryAddEffect((Unit *)target, c1, c2, c3, c4, c5, SkillData_Get24(a.id), ((Unit *)unit)->side, true);
            if (kind == 0xB && a.id != 0x24) {
                int side = 0;
                if (((Unit *)target)->side == 0 || ((Unit *)target)->side == 2)
                    side = 1;
                Battle *b = Battle_Get();
                if (b)
                    BattleHud_ShowDamage(b->hud, side, -1, 0xC, 0, 0, ((Unit *)unit)->hitFlags);
            }
            if (a.id == 0x24)
                ((Unit *)unit)->foe->hitFlags |= 0x10000;
        }
        if (!ok)
            r.action = -1;
        if (Any((Unit *)target, 0x18) && !b2) {
            a.hp = 0;
            if (!((Unit *)unit)->Is(0x800) && !((Unit *)unit)->Is(0x1000) && !((Unit *)unit)->Is(0x2000))
                ((Unit *)unit)->Mark(0x10000);
        }
        if (kind == 0x22) {
            ((Unit *)unit)->AddGauge(a.mp);
        } else {
            ((Unit *)unit)->AddDamage(a.hp);
        }
        if (a.reduction && !b0) {
            BattleUnit_ReactToHit((Unit *)target);
            ((Unit *)unit)->Mark(1);
        } else if (b1) {
            R q;
            q.sound = -1;
            q.bone = 7;
            q.effect = 0x100700A;
            BattleUnit_StartHitEffect((Unit *)target, q);
            ((Unit *)target)->reactFlags &= ~2;
            ((Unit *)unit)->Mark(2);
        }
        if (a.crit)
            ((Unit *)unit)->Mark(4);
        if (a.id == 0x199 && Has(((Unit *)target)->ailmentFlags, 4)) {
            ((Unit *)target)->GrowStack();
        }
        if (ok && Any((Unit *)target, 0x16)) {
            int v = Skill_GetMpCost(a.id, ((Unit *)unit)->actor, 1);
            Chara_AddMp(((Unit *)target)->actor, v);
            Battle *b = Battle_Get();
            if (b)
                BattleHud_ShowRecovery(b->hud, ((Unit *)target)->side, -1, v, 0xC, 0, 0, 0);
            r.action = 8;
            BattleUnit_PlayHitEffect((Unit *)target);
            ((Unit *)unit)->Mark(1);
        }
    } else if (a.reduction)
        r.action = -1;
    if (Any((Unit *)target, 0x18) && !b2)
        r.action = -1;
    if (a.reduction && !b0)
        r.action = -1;
    BattleUnit_StartHitEffect((Unit *)target, r);
}
