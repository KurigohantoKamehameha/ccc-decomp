#include "game/save.h"
#include "game/battle.h"
#include "game/battle_hud_funcs.h"
#include "game/skill_data_funcs.h"
#include "game/save_funcs.h"
#include "game/battle_funcs.h"
#include "game/master_funcs.h"
#include "game/var_funcs.h"
#include "game/battle_unit_funcs.h"
#include "game/libc_funcs.h"
#include "game/enemy_id_funcs.h"
#include "game/screen_fx_funcs.h"
#include "game/inventory_funcs.h"
#include "game/chara_ids.h"
#include "game/story_vars.h"

struct BattleUnitView : BattleUnit {
    void Ad(int n) { totalDamage += n; }

    bool Save() const
    {
        return Id() == CHARA_SABER || Id() == CHARA_CASTER || Id() == CHARA_ARCHER || Id() == CHARA_GILGAMESH;
    }

    int Id() const { return kind; }

    bool Is(int k) const { return kind == k; }
};

template <class T> inline const T &ClT(const T &v, const T &lo, const T &hi)
{
    return v < lo ? lo : hi < v ? hi : v;
}

struct Rs {
    int a, b, c, d, e, f, g;
};

extern "C" {
int Chara_GetExtraSkill(int, int, int);
int Chara_GetMaxMp(int);
int Chara_GetMaxHp(int);
void Chara_AddMp(int, int);
void Chara_AddHp(int, int);
int Chara_GetLevel(int);
short Chara_GetExp(int);
short Chara_GetMoney(int);
short Chara_GetDropRate(int);
int Chara_GetLuck(int);
short Chara_GetRareDropRate(int);
int Chara_GetDropKind(int, int);
int Chara_GetDropId(int, int);
float Chara_GetHpPercent(int);
int Chara_GetKind(int);
int func_08821E40(int);
void BattleHud_StartResult(struct BattleHud *, Rs *);
}

struct Rn {
    unsigned seed;

    Rn() { seed = rand(); }

    unsigned short Next()
    {
        seed = seed * 0x343FD + 0x269EC3;
        return (seed >> 16) & 0x7FFF;
    }

    int Pct() { return Next() % 100 + 1; }
};

inline int Max(const int &a, const int &b)
{
    return a < b ? b : a;
}

inline int Clv(int v, int lo, int hi)
{
    return v < lo ? lo : hi < v ? hi : v;
}

inline int Mx2(const int &a, const int &b)
{
    return b > a ? b : a;
}

inline int Mxv(int a, int b)
{
    return Max(a, b);
}

inline void Inc(int &r, int a, int lo, int hi)
{
    r += a;
    r = ClT(r, lo, hi);
}

inline bool Sv5(const BattleUnitView &u)
{
    return u.Id() == CHARA_SABER || u.Id() == CHARA_CASTER || u.Id() == CHARA_ARCHER || u.Id() == CHARA_GILGAMESH;
}

inline bool Sv4(BattleUnitView *unit)
{
    return unit->Id() == CHARA_SABER || unit->Id() == CHARA_CASTER || unit->Id() == CHARA_ARCHER ||
           unit->Id() == CHARA_GILGAMESH;
}

inline int Clamp(const int &v, const int &lo, const int &hi)
{
    return v < lo ? lo : hi < v ? hi : v;
}

inline int Kx(BattleUnitView *unit)
{
    if (unit->Id() == CHARA_SABER)
        return 0;
    if (unit->Id() == CHARA_ARCHER)
        return 1;
    if (unit->Id() == CHARA_CASTER)
        return 2;
    return 3;
}

inline int Kp(Battle *battle, BattleUnitView *unit)
{
    return Chara_GetHpPercent(((int)unit->actor)) <= 30.0f ? 2 : 1;
}

void Battle_StartResult(Battle *battle)
{
    Rs z;
    int a, b;
    battle->phase = 8;
    BattleHud_SetHelpText(battle->hud, 0, 0);
    ScreenFx_SetFilterOn(0);
    if (!battle->outcome) {
        int aa, zz, mm;
        mm = 0;
        aa = 0;
        zz = 0;
        BattleUnitArray &l = battle->unitArray;
        if (((BattleUnitView *)l.u[0])->Id() == CHARA_SABER || ((BattleUnitView *)l.u[0])->Id() == CHARA_CASTER ||
            ((BattleUnitView *)l.u[0])->Id() == CHARA_ARCHER || ((BattleUnitView *)l.u[0])->Id() == CHARA_GILGAMESH) {
            int z0 = 0;
            for (int j = 0; j < 6; j++) {
                int sk = Chara_GetExtraSkill(((int)l.u[0]->actor), j, z0);
                if (SkillData_Get0E(sk) == 0x1A) {
                    if (SkillData_Get12(sk) == 0x29)
                        mm = SkillData_Get10(sk);
                    else if (SkillData_Get12(sk) == 0x2C) {
                        int p = SkillData_Get10(sk);
                        int h = Chara_GetMaxMp(((int)l.u[0]->actor));
                        h = (int)((float)(h * p) / 100.0f);
                        Chara_AddMp(((int)l.u[0]->actor), h);
                    } else if (SkillData_Get12(sk) == 0x2B) {
                        int p = SkillData_Get10(sk);
                        int h = Chara_GetMaxHp(((int)l.u[0]->actor));
                        h = (int)((float)(h * p) / 100.0f);
                        Chara_AddHp(((int)l.u[0]->actor), h);
                    } else if (SkillData_Get12(sk) == 0x28)
                        zz = SkillData_Get10(sk);
                    else if (SkillData_Get12(sk) == 0x2A)
                        aa = SkillData_Get10(sk);
                }
            }
        }
        int l1 = 1, l0;
        if (l.u[2])
            l1 = Chara_GetLevel(((int)l.u[2]->actor));
        if (l.u[3])
            l0 = Chara_GetLevel(((int)l.u[3]->actor));
        else
            l0 = Chara_GetLevel(((int)l.u[1]->actor));
        int one = 0;
        if (l.u[2]) {
            a = 0;
            b = 0;
            Master_GetEquipMpEffects(l.u[2]->actor, &a, &b, 0);
            one = l.u[2]->kind == 1;
        }
        int kd = 0;
        if (((BattleUnitView *)l.u[0])->Id() == CHARA_SABER)
            kd = 0;
        else if (((BattleUnitView *)l.u[0])->Id() == CHARA_ARCHER)
            kd = 1;
        else if (((BattleUnitView *)l.u[0])->Id() == CHARA_CASTER)
            kd = 2;
        else
            kd = 3;
        BattleUnitView *foe = (BattleUnitView *)l.u[1];
        int ex = Chara_GetExp(((int)foe->actor));
        int v = 0;
        if (l1 < 0x63) {
            int d = l1 - l0;
            if (d <= 0)
                v = ex;
            else if (d < 6) {
                v = ex;
                for (int k = 0; k < d; k++)
                    v = (int)(float)v;
            } else
                v = (int)(float)ex;
            v = (int)((float)(v * (aa + 100)) / 100.0f);
        }
        v = Max(v, 0);
        battle->rewardExp = v;
        battle->rewardExp = Clamp(battle->rewardExp, 0, 99999);
        int g = (int)((float)(Chara_GetMoney(((int)l.u[1]->actor)) * 100) / 100.0f);
        if (!Save_GetDifficulty())
            g = (int)((float)g * 125.0f / 100.0f);
        if (zz > 0)
            g = (int)((float)g * ((float)(zz + 100) / 100.0f));
        battle->rewardMoney = g;
        int r = Chara_GetDropRate(((int)l.u[1]->actor));
        int lk = Chara_GetLuck(((int)l.u[0]->actor));
        float m;
        if (!Save_GetDifficulty())
            m = 1.25f;
        else
            m = 1.0f;
        int x;
        {
            int y = (int)((float)(r * (lk + 0xFF)) / 255.0f * (float)(mm + 100) / 100.0f * m);
            x = Clamp(y, 0, 100);
        }
        {
            Rn rn;
            if (x >= rn.Pct()) {
                float q = (float)Chara_GetRareDropRate(((int)l.u[1]->actor)) / 255.0f;
                int w = (int)(q * 100.0f) >= rn.Pct();
                int it = Chara_GetDropKind(((int)l.u[1]->actor), w);
                int n = Clamp(Chara_GetDropId(((int)l.u[1]->actor), w), 0, 5);
                battle->dropCategory = it;
                battle->dropItem = n;
                battle->dropCount = 1;
                if (battle->dropCategory != -1 && battle->dropItem != -1 && battle->dropCount > 0)
                    Inventory_Add(battle->dropCategory, battle->dropItem, battle->dropCount);
            }
        }
        int m1 = EnemyId_GetIndex(l.u[1]->kind);
        if (m1 != -1) {
            ((int *)&g_Save.enemyKills)[m1]++;
            ((int *)&g_Save.enemyKills)[m1] = Clamp(((int *)&g_Save.enemyKills)[m1], 0, 255);
        }
        for (int i = 0; i < 4; i++) {
            BattleUnitView *unit = (BattleUnitView *)l.At(i);
            if (unit)
                unit->Ad(unit->turnDamage);
        }
        int k;
        if (battle->perfectFlags & 1) {
            if (l.u[1]->kind != 0x2F)
                Var_AddClamp(VAR_PERFECT_WINS, 1, 0, 9999999);
            k = 0;
        } else {
            if (Chara_GetHpPercent(((int)l.u[0]->actor)) <= 30.0f)
                k = 2;
            else
                k = 1;
        }
        if (EnemyId_IsGroup6FMember(((BattleUnitView *)l.u[1])->Id()))
            Var_AddClamp(0x26, 1, 0, 9999999);
        if (m1 != -1)
            Var_AddClamp(0x2A, 1, 0, 9999999);
        Var_AddClamp(0x28, l.u[0]->totalDamage, 0, 9999999);
        Var_AddClamp(0x2E, l.u[1]->totalDamage, 0, 9999999);
        if (Chara_GetKind(((int)l.u[1]->actor)) != 1 || func_08821E40(l.u[1]->kind)) {
            if (k == 0)
                BattleUnit_PlayVoice((BattleUnitView *)l.u[0], 0x19, 0);
            else if (k == 1)
                BattleUnit_PlayVoice((BattleUnitView *)l.u[0], 0x1A, 0);
            else if (k == 2)
                BattleUnit_PlayVoice((BattleUnitView *)l.u[0], 0x1B, 0);
        }
        z.a = l1;
        z.b = battle->rewardExp;
        z.c = battle->rewardMoney;
        z.d = battle->dropCategory;
        z.e = battle->dropItem;
        z.f = one;
        z.g = kd;
        BattleHud_StartResult(battle->hud, &z);
    }
}
