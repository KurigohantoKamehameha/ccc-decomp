#include "game/battle.h"

struct __attribute__((aligned(16))) V { float x, y, z; int w; V() {} V(const V &o) : x(o.x), y(o.y), z(o.z) {} };
inline V V0() { V z; z.z = z.y = z.x = 0.0f; return z; }
struct Unit;
struct R { int f0; Unit *f4; int f8, fC, f10, f14, f18; V v; unsigned char f30, f31; R(const R &o) : f0(o.f0), f4(o.f4), f8(o.f8), fC(o.fC), f10(o.f10), f14(o.f14), f18(o.f18), v(o.v), f30(o.f30), f31(o.f31) {} R() { f18 = -1; f14 = -1; f0 = -1; f4 = 0; v = V0(); f30 = 1; f31 = 0; } };
struct Fg { int v[7][3]; };
struct A { unsigned char f0; int f4; unsigned char f8; int fC, f10, f14; float f18, f1C, f20, f24, f28, f2C, f30; int f34, f38; };
struct Q { char _0[0xDC]; int fDC[6]; int fF4; int r[5]; };
inline int Min(const int &v, const int &hi) { int r = v; if (hi < v) r = hi; return r; }
inline int Clamp(const int &v, const int &lo, const int &hi) { int r = lo; if (!(v < lo)) { r = hi; if (!(r < v)) r = v; } return r; }
struct Unit { int f0; Unit* f4; char pad8[0xC]; int f14; char pad18[0x38]; int f50; char pad54[0xE8]; int f13C; int f140; char pad144[0x4]; int f148; char pad14C[0x4]; int f150; char pad154[0x2C]; Fg f180; int a1D4[7][35], a5A8[7][35], a97C[7][35], aD50[7][35]; char pad1124[0x18]; int f113C; char pad1140[0x4]; int f1144; char pad1148[0x108]; int f1250; int f1254; void Clear(int i, int j); void AddDamage(const int &v) { f1250 += v; f13C += v; } void AddGauge(int v) { f1250 += v; f1254 |= 0x20000; } void Mark(int m) { f1254 |= m; } void AddCombo(int v) { if (f1144 < 10) { f1144 += v; f1144 = Clamp(f1144, 0, 6); } } void GrowStack() { if (f150 <= 0) f150 = 1; f150 += f150; f148++; } bool Is(int m) const { return (f1254 & m) != 0; } };
struct Sides { Q q[2]; int Get(int i, int j) const { return q[i].fDC[j]; } int F4(int i) const { return q[i].fF4; } };

extern "C" { int SkillData_Get04(int); int SkillData_Get0E(int); int SkillData_Get10(int); int SkillData_Get12(int); int SkillData_Get14(int); int SkillData_Get1E(int); int SkillData_Get20(int); int SkillData_Get22(int); int SkillData_Get24(int); float BattleUnit_GetMagicAttackMod(Unit *); float BattleUnit_GetMagicDefenseMod(Unit *); float BattleUnit_GetAttackMod(Unit *, int); float BattleUnit_GetDefenseMod(Unit *); float BattleUnit_GetCritMod(Unit *); int BattleUnit_GetDamageCut(Unit *); int Chara_GetMagic(int); int Chara_GetMaxHp(int); int Chara_GetHp(int);
void Flag_Split(int, int *, int *); unsigned char Skill_Apply(int, int, A *, int *); void Chara_AddHp(int, int); void BattleHud_ShowRecovery(struct BattleHud *, int, int, int, int, int, int, int); int BattleUnit_StealBuffs(Unit *, Unit *); int BattleUnit_ApplyCure(Unit *, int, int); void BattleHud_ShowDamage(struct BattleHud *, int, int, int, int, int, int);
void BattleUnit_TryAddEffect(Unit *, int, int, int, int, int, int, int, bool); void BattleUnit_ReactToHit(Unit *); void BattleUnit_StartHitEffect(Unit *, R); int Skill_GetMpCost(int, int, int); void Chara_AddMp(int, int); void BattleUnit_PlayHitEffect(Unit *); }
inline bool Bt(const int (*f)[3], int i, int n) { int w, k; Flag_Split(n, &w, &k); return (f[i][w] & (1 << k)) != 0; }
inline bool Any(Unit *u, int f) { int n = 0; for (int i = 0; i < 7; i++) if (Bt(u->f180.v, i, f)) n++; return n > 0; }
inline void Unit::Clear(int i, int j) { int w, k; Flag_Split(j, &w, &k); f180.v[i][w] &= ~(1 << k); aD50[i][j] = 0; a97C[i][j] = 0; a5A8[i][j] = 0; a1D4[i][j] = 0; }
inline bool Has(int f, int m) { return (f & m) != 0; }
inline void SetCrit(A *p, const Unit *t) { p->f14 = t->f50 == 8 ? 2 : 0; }
extern "C" void BattleUnit_ApplySkill(Unit *u, Unit *t, R r, A a)
{
    SetCrit(&a, t);
    bool b0 = false; if (SkillData_Get04(a.f4) == 3) b0 = true; else if (a.f4 == 0x160) b0 = true;
    int kind = SkillData_Get0E(a.f4);
    bool b2 = false; if (kind == 0x18) { a.f0 = 0; a.f14 = 0; b2 = true; }
    if (r.f30) {
        int x = u->f0, y = t->f0;
        a.f18 = BattleUnit_GetMagicAttackMod(u); a.f1C = BattleUnit_GetMagicDefenseMod(t); a.f20 = BattleUnit_GetAttackMod(u, 0); a.f24 = BattleUnit_GetDefenseMod(t); a.f28 = BattleUnit_GetCritMod(u); a.f2C = BattleUnit_GetCritMod(t); a.f34 = BattleUnit_GetDamageCut(t);
        int k24 = SkillData_Get24(a.f4);
        bool b1 = false;
        if (kind == 0xF || kind == 0x20) {
            int p = SkillData_Get10(a.f4); int q = Chara_GetMagic(u->f0);
            float c = u->f1144 < 7 ? (float)Min(u->f1144, 5) : 10.0f;
            a.f30 = (float)p * (c * ((float)q / 255.0f * 15.0f + 5.0f) + 100.0f) / 100.0f / 100.0f;
        } else if (kind == 0x10) {
            int p = SkillData_Get10(a.f4); int sd = u->f14; int sum = 0;
            if (sd == 0 || sd == 1) { Battle *b = Battle_Get(); if (b) { for (int j = 0; j < b->actionIdx; j++) sum += ((Sides *)b->side)->Get(sd, j); } }
            a.f30 = ((float)p + (float)(p * sum) / 10.0f) / 100.0f;
        } else if (kind == 0x13) {
            int p = SkillData_Get10(a.f4); int mx = Chara_GetMaxHp(u->f0); int hp = Chara_GetHp(u->f0);
            a.f30 = (float)(p + p * (mx - hp) / mx) / 100.0f;
        } else if (kind == 0x14) {
            Battle *b = Battle_Get(); if (b) a.f38 = ((Sides *)b->side)->F4(t->f14);
        } else if (kind == 0x18) {
            u->Mark(0x10); t->Clear(0, 0x14);
        } else if (kind == 0x1C) {
            int p = SkillData_Get10(a.f4); u->AddCombo(p);
        }
        if (kind == 0x14 || kind == 0x15 || kind == 0x18 || kind == 0x1E || kind == 0x1F || kind == 0x20 || kind == 0x21) { if (a.f14) { a.f14 = 0; b1 = true; } }
        unsigned char ok = Skill_Apply(x, y, &a, &kind);
        if (kind == 0x25 && a.fC > 0) {
            int h = (int)(float)a.fC; Chara_AddHp(x, h);
            Battle *b = Battle_Get(); if (b) BattleHud_ShowRecovery(b->hud, u->f14, h, -1, 0xC, 0, 0, 0);
        }
        if (kind == 0x26) { if (BattleUnit_StealBuffs(t, u)) u->Mark(0x4000); } else if (kind == 0x27) k24 = 2;
        if (BattleUnit_ApplyCure(t, kind, k24)) {
            if (kind == 0x27) u->Mark(0x4000);
            else { int side = 0; if (t->f14 == 0 || t->f14 == 2) side = 1; Battle *b = Battle_Get(); if (b) BattleHud_ShowDamage(b->hud, side, -1, 0xC, 0, 0, 0x4000); }
        }
        if (r.f14) {
            int c1 = SkillData_Get12(a.f4), c2 = SkillData_Get14(a.f4), c3 = SkillData_Get1E(a.f4), c4 = SkillData_Get20(a.f4), c5 = SkillData_Get22(a.f4);
            BattleUnit_TryAddEffect(t, c1, c2, c3, c4, c5, SkillData_Get24(a.f4), u->f14, true);
            if (kind == 0xB && a.f4 != 0x24) { int side = 0; if (t->f14 == 0 || t->f14 == 2) side = 1; Battle *b = Battle_Get(); if (b) BattleHud_ShowDamage(b->hud, side, -1, 0xC, 0, 0, u->f1254); }
            if (a.f4 == 0x24) u->f4->f1254 |= 0x10000;
        }
        if (!ok) r.f18 = -1;
        if (Any(t, 0x18) && !b2) { a.fC = 0; if (!u->Is(0x800) && !u->Is(0x1000) && !u->Is(0x2000)) u->Mark(0x10000); }
        if (kind == 0x22) { u->AddGauge(a.f10); } else { u->AddDamage(a.fC); }
        if (a.f14 && !b0) { BattleUnit_ReactToHit(t); u->Mark(1); }
        else if (b1) { R q; q.f8 = -1; q.fC = 7; q.f10 = 0x100700A; BattleUnit_StartHitEffect(t, q); t->f113C &= ~2; u->Mark(2); }
        if (a.f8) u->Mark(4);
        if (a.f4 == 0x199 && Has(t->f140, 4)) { t->GrowStack(); }
        if (ok && Any(t, 0x16)) {
            int v = Skill_GetMpCost(a.f4, u->f0, 1); Chara_AddMp(t->f0, v);
            Battle *b = Battle_Get(); if (b) BattleHud_ShowRecovery(b->hud, t->f14, -1, v, 0xC, 0, 0, 0);
            r.f18 = 8; BattleUnit_PlayHitEffect(t); u->Mark(1);
        }
    } else if (a.f14) r.f18 = -1;
    if (Any(t, 0x18) && !b2) r.f18 = -1;
    if (a.f14 && !b0) r.f18 = -1;
    BattleUnit_StartHitEffect(t, r);
}
