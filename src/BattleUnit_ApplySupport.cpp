#include "game/battle_unit.h"
#include "game/battle.h"
struct __attribute__((aligned(16))) V { float x, y, z; int w; V() {} V(const V &o) : x(o.x), y(o.y), z(o.z) {} };
struct R { int f0; BattleUnit *f4; int f8, fC, f10, f14, f18; V v; unsigned char f30, f31; R(const R &o) : f0(o.f0), f4(o.f4), f8(o.f8), fC(o.fC), f10(o.f10), f14(o.f14), f18(o.f18), v(o.v), f30(o.f30), f31(o.f31) {} R() {} };
struct Bb { unsigned char f0; int f4, f8, fC, f10, f14, f18, f1C; unsigned char f20; int f24, f28, f2C, f30, f34, f38; float f3C; int f40; int Is20() const { return f20; } };

extern "C" { float BattleUnit_GetMagicDefenseMod(BattleUnit *); int BattleUnit_GetDamageCut(BattleUnit *); unsigned char Action_Apply(int, int, Bb *, int *); int BattleUnit_ApplyCure(BattleUnit *, int, int); void BattleHud_ShowDamage(struct BattleHud *, int, int, int, int, int, int); int BattleUnit_TryAddEffect(BattleUnit *, int, int, int, int, int, int, int, int); int BattleUnit_IsServant(BattleUnit *); void BattleUnit_PlayVoice(BattleUnit *, int, int);
void BattleHud_ShowRecovery(struct BattleHud *, int, int, int, int, int, int, int); void BattleUnit_RefreshIdle(BattleUnit *); int Skill_GetMpCost(int, Actor *, int); void Chara_AddMp(Actor *, int); void BattleUnit_PlayHitEffect(BattleUnit *); void BattleUnit_StartHitEffect(BattleUnit *, R); void Flag_Split(int, int *, int *); }
inline void AddC(int &a, int v) { a += v; }
inline bool Bt(const int (*f)[3], int i, int n) { int w, k; Flag_Split(n, &w, &k); return (f[i][w] & (1 << k)) != 0; }
inline bool Any(BattleUnit *u, int f) { int n = 0; for (int i = 0; i < 7; i++) if (Bt((const int (*)[3])((int *)&u->effects), i, f)) n++; return n > 0; }
struct Bv { unsigned char v[0x44]; };
inline int Pos(int v) { int r = -1; if (v > 0) r = v; return r; }
extern "C" void BattleUnit_ApplySupport(BattleUnit *unit, BattleUnit *battle, R r, Bb b)
{
    unsigned int kv2801 = 1u;
    if (r.f30)
    {
        int x = (int)unit->actor, y = (int)battle->actor;
        b.f3C = BattleUnit_GetMagicDefenseMod(battle);
        b.f40 = BattleUnit_GetDamageCut(battle);
        int aid = -1;
        unsigned char ok = Action_Apply(x, y, &b, &aid);
        if (BattleUnit_ApplyCure(battle, aid, b.f38))
        {
            int side = 0;
            if (battle->side == 0 || battle->side == 2)
                side = 1;
            Battle *bt = Battle_Get();
            if (bt)
                BattleHud_ShowDamage(bt->hud, side, -1, 0xC, 0, 0, 0x4000);
        }
        if (battle->hitFlags)
            b.f20 = 1;
        if (r.f14)
        {
            int zkd = b.f24;
            if (BattleUnit_TryAddEffect(battle, zkd, b.f28, b.f2C, b.f30, b.f34, b.f38, unit->side, kv2801) && zkd == 9 && BattleUnit_IsServant(unit->servant))
                BattleUnit_PlayVoice(unit->servant, 0x16, 0);
            if (aid == 0xB)
            {
                int side = 0;
                if (battle->side == 0 || battle->side == 2)
                    side = 1;
                Battle *bt = Battle_Get();
                if (bt)
                    BattleHud_ShowDamage(bt->hud, side, -1, 0xC, 0, 0, unit->hitFlags);
            }
        }
        if (!ok)
            r.f18 = -1;
        else
            if (!((Bv *)&b)->v[0x20] && Any(battle, 0x18))
                b.f14 = 0;
        if (aid == 0x22)
        {
            unit->damageTotal += b.f18;
            unit->hitFlags |= 0x20000;
        }
        else
            unit->damageTotal += b.f14;
        if (!((Bv *)&b)->v[0x20])
            AddC(unit->turnDamage, b.f14);
        if (((Bv *)&b)->v[0x20])
        {
            int d = Pos(b.f14), e = Pos(b.f18);
            Battle *bt = Battle_Get();
            if (bt)
                BattleHud_ShowRecovery(bt->hud, battle->side, d, e, 0xC, 0, 0, battle->hitFlags);
            battle->f124C = 0;
            battle->damageTotal = 0;
            battle->hitFlags = 0;
            if (d > 0)
                BattleUnit_RefreshIdle(battle);
        }
        else
            if (ok && b.f4 == 1 && Any(battle, 0x16))
            {
                int v = Skill_GetMpCost(b.f10, unit->actor, 1);
                Chara_AddMp(battle->actor, v);
                Battle *bt = Battle_Get();
                if (bt)
                    BattleHud_ShowRecovery(bt->hud, battle->side, -1, v, 0xC, 0, 0, 0);
                r.f18 = 8;
                BattleUnit_PlayHitEffect(battle);
                unit->hitFlags |= 1;
            }
        int k = unit->side;
        if ((k == 2 && battle->side == 0) || (k == 3 && battle->side == 1))
        {
            if (BattleUnit_IsServant(battle))
                BattleUnit_PlayVoice(battle, 0x14, 0);
        }
    }
    BattleUnit_StartHitEffect(battle, r);
}
