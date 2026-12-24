#define BATTLE_UNIT_ARRAY
#include "game/battle.h"
struct BattleUnitView : BattleUnit {
    void Ad(int n) { totalDamage += n; }
    bool Sv() const { return Id() == 0x11 || Id() == 0x13 || Id() == 0x12 || Id() == 0x14; }
    int Id() const { return kind; }
    bool Is(int k) const { return kind == k; }
};

template<class T> inline const T &ClT(const T &v, const T &lo, const T &hi) { return v < lo ? lo : hi < v ? hi : v; }
struct Sv { char _0[0xCE4]; int fCE4[64]; void Inc(int i) { fCE4[i]++; fCE4[i] = ClT<int>(fCE4[i], 0, 255); } };
struct Rs { int a, b, c, d, e, f, g; };
extern "C" { extern Sv g_Save; int rand(void); int SkillData_Get0E(int); int SkillData_Get10(int); int SkillData_Get12(int); void BattleHud_SetHelpText(struct BattleHud *, int, int); void ScreenFx_SetFilterOn(int); int Chara_GetExtraSkill(int, int, int); int Chara_GetMaxMp(int); int Chara_GetMaxHp(int); void Chara_AddMp(int, int); void Chara_AddHp(int, int); int Chara_GetLevel(int); void Master_GetEquipMpEffects(int, int *, int *, int);
int Chara_GetExp(int); int Chara_GetMoney(int); int Save_GetDifficulty(void); int Chara_GetDropRate(int); int Chara_GetLuck(int); int Chara_GetRareDropRate(int); int Chara_GetDropKind(int, int); int Chara_GetDropId(int, int); void Inventory_Add(int, int, int); int EnemyId_GetIndex(int); void Var_AddClamp(int, int, int, int); float Chara_GetHpPercent(int); int func_088267CC(int); int Chara_GetKind(int); int func_08821E40(int); void BattleUnit_PlayVoice(BattleUnitView *, int, int); void BattleHud_StartResult(struct BattleHud *, Rs *); }
struct Rn { unsigned seed; Rn() { seed = rand(); } unsigned short Next() { seed = seed * 0x343FD + 0x269EC3; return (seed >> 16) & 0x7FFF; } int Pct() { return Next() % 100 + 1; } };
inline int Max(const int &a, const int &b) { return a < b ? b : a; }
inline int Clv(int v, int lo, int hi) { return v < lo ? lo : hi < v ? hi : v; }
inline int Mx2(const int &a, const int &b) { return b > a ? b : a; }
inline int Mxv(int a, int b) { return Max(a, b); }
inline void Inc(int &r, int a, int lo, int hi) { r += a; r = ClT(r, lo, hi); }
inline bool Sv5(const BattleUnitView &u) { return u.Id() == 0x11 || u.Id() == 0x13 || u.Id() == 0x12 || u.Id() == 0x14; }
inline bool Sv4(BattleUnitView *u) { return u->Id() == 0x11 || u->Id() == 0x13 || u->Id() == 0x12 || u->Id() == 0x14; }
inline int Clamp(const int &v, const int &lo, const int &hi) { return v < lo ? lo : hi < v ? hi : v; }
inline int Kx(BattleUnitView *u) { if (u->Id() == 0x11) return 0; if (u->Id() == 0x12) return 1; if (u->Id() == 0x13) return 2; return 3; }
inline int Kp(Battle *s, BattleUnitView *u) { return Chara_GetHpPercent(((int)u->actor)) <= 30.0f ? 2 : 1; }
extern "C" void Battle_StartResult(Battle *s)
{
    Rs z; int a, b; s->phase = 8;
    BattleHud_SetHelpText(s->hud, 0, 0); ScreenFx_SetFilterOn(0);
    if (!s->fC0) {
int aa, zz, mm; mm = 0; aa = 0; zz = 0; BattleUnitArray &l = s->units;
    if (((BattleUnitView *)l.u[0])->Id() == 0x11 || ((BattleUnitView *)l.u[0])->Id() == 0x13 || ((BattleUnitView *)l.u[0])->Id() == 0x12 || ((BattleUnitView *)l.u[0])->Id() == 0x14) {
        int z0 = 0;
        for (int j = 0; j < 6; j++) {
            int sk = Chara_GetExtraSkill(((int)l.u[0]->actor), j, z0);
            if (SkillData_Get0E(sk) == 0x1A) {
                if (SkillData_Get12(sk) == 0x29) mm = SkillData_Get10(sk);
                else if (SkillData_Get12(sk) == 0x2C) { int p = SkillData_Get10(sk); int h = Chara_GetMaxMp(((int)l.u[0]->actor)); h = (int)((float)(h * p) / 100.0f); Chara_AddMp(((int)l.u[0]->actor), h); }
                else if (SkillData_Get12(sk) == 0x2B) { int p = SkillData_Get10(sk); int h = Chara_GetMaxHp(((int)l.u[0]->actor)); h = (int)((float)(h * p) / 100.0f); Chara_AddHp(((int)l.u[0]->actor), h); }
                else if (SkillData_Get12(sk) == 0x28) zz = SkillData_Get10(sk);
                else if (SkillData_Get12(sk) == 0x2A) aa = SkillData_Get10(sk);
            }
        }
    }
    int l1 = 1, l0;
    if (l.u[2]) l1 = Chara_GetLevel(((int)l.u[2]->actor));
    if (l.u[3]) l0 = Chara_GetLevel(((int)l.u[3]->actor)); else l0 = Chara_GetLevel(((int)l.u[1]->actor));
    int one = 0;
    if (l.u[2]) { a = 0; b = 0; Master_GetEquipMpEffects(((int)l.u[2]->actor), &a, &b, 0); one = l.u[2]->kind == 1; }
    int kd = 0; if (((BattleUnitView *)l.u[0])->Id() == 0x11) kd = 0; else if (((BattleUnitView *)l.u[0])->Id() == 0x12) kd = 1; else if (((BattleUnitView *)l.u[0])->Id() == 0x13) kd = 2; else kd = 3;
    BattleUnitView *foe = (BattleUnitView *)l.u[1]; int ex = Chara_GetExp(((int)foe->actor));
    int v = 0;
    if (l1 < 0x63) {
        int d = l1 - l0;
        if (d <= 0) v = ex;
        else if (d < 6) { v = ex; for (int k = 0; k < d; k++) v = (int)(float)v; }
        else v = (int)(float)ex;
        v = (int)((float)(v * (aa + 100)) / 100.0f);
    }
    v = Max(v, 0);
    s->rewardExp = v; s->rewardExp = Clamp(s->rewardExp, 0, 99999);
    int g = (int)((float)(Chara_GetMoney(((int)l.u[1]->actor)) * 100) / 100.0f);
    if (!Save_GetDifficulty()) g = (int)((float)g * 125.0f / 100.0f);
    if (zz > 0) g = (int)((float)g * ((float)(zz + 100) / 100.0f));
    s->rewardMoney = g;
    int r = Chara_GetDropRate(((int)l.u[1]->actor));
    int lk = Chara_GetLuck(((int)l.u[0]->actor));
    float m; if (!Save_GetDifficulty()) m = 1.25f; else m = 1.0f;
    int x; { int y = (int)((float)(r * (lk + 0xFF)) / 255.0f * (float)(mm + 100) / 100.0f * m); x = Clamp(y, 0, 100); }
    { Rn rn;
    if (x >= rn.Pct()) {
        float q = (float)Chara_GetRareDropRate(((int)l.u[1]->actor)) / 255.0f;
        int w = (int)(q * 100.0f) >= rn.Pct();
        int it = Chara_GetDropKind(((int)l.u[1]->actor), w);
        int n = Clamp(Chara_GetDropId(((int)l.u[1]->actor), w), 0, 5);
        s->dropCategory = it; s->dropItem = n; s->dropCount = 1;
        if (s->dropCategory != -1 && s->dropItem != -1 && s->dropCount > 0) Inventory_Add(s->dropCategory, s->dropItem, s->dropCount);
    } }
    int m1 = EnemyId_GetIndex(l.u[1]->kind);
    if (m1 != -1) { g_Save.fCE4[m1]++; g_Save.fCE4[m1] = Clamp(g_Save.fCE4[m1], 0, 255); }
    for (int i = 0; i < 4; i++) { BattleUnitView *u = (BattleUnitView *)l.At(i); if (u) u->Ad(u->turnDamage); }
    int k;
    if (s->fC8 & 1) { if (l.u[1]->kind != 0x2F) Var_AddClamp(0x25, 1, 0, 9999999); k = 0; }
    else { if (Chara_GetHpPercent(((int)l.u[0]->actor)) <= 30.0f) k = 2; else k = 1; }
    if (func_088267CC(((BattleUnitView *)l.u[1])->Id())) Var_AddClamp(0x26, 1, 0, 9999999);
    if (m1 != -1) Var_AddClamp(0x2A, 1, 0, 9999999);
    Var_AddClamp(0x28, l.u[0]->totalDamage, 0, 9999999); Var_AddClamp(0x2E, l.u[1]->totalDamage, 0, 9999999);
    if (Chara_GetKind(((int)l.u[1]->actor)) != 1 || func_08821E40(l.u[1]->kind)) {
        if (k == 0) BattleUnit_PlayVoice((BattleUnitView *)l.u[0], 0x19, 0); else if (k == 1) BattleUnit_PlayVoice((BattleUnitView *)l.u[0], 0x1A, 0); else if (k == 2) BattleUnit_PlayVoice((BattleUnitView *)l.u[0], 0x1B, 0);
    }
    z.a = l1; z.b = s->rewardExp; z.c = s->rewardMoney; z.d = s->dropCategory; z.e = s->dropItem; z.f = one; z.g = kd;
    BattleHud_StartResult(s->hud, &z);
}
}
