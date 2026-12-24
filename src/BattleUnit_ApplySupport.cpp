#include "game/battle_unit.h"
#include "game/battle.h"
struct __attribute__((aligned(16))) V { float x, y, z; int w; V() {} V(const V &o) : x(o.x), y(o.y), z(o.z) {} };
struct R { int frame; BattleUnit *source; int sound, bone, effect, addsEffect, action; V v; unsigned char applies, mode; R(const R &o) : frame(o.frame), source(o.source), sound(o.sound), bone(o.bone), effect(o.effect), addsEffect(o.addsEffect), action(o.action), v(o.v), applies(o.applies), mode(o.mode) {} R() {} };
struct Bb { unsigned char preview; int kind, category, item, skill, hp, mp, reduction; unsigned char recovery; int effect0, effect1, effect2, effect3, effect4, effect5; float resistance; int defense; int Is20() const { return recovery; } };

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
    if (r.applies)
    {
        int x = (int)unit->actor, y = (int)battle->actor;
        b.resistance = BattleUnit_GetMagicDefenseMod(battle);
        b.defense = BattleUnit_GetDamageCut(battle);
        int aid = -1;
        unsigned char ok = Action_Apply(x, y, &b, &aid);
        if (BattleUnit_ApplyCure(battle, aid, b.effect5))
        {
            int side = 0;
            if (battle->side == 0 || battle->side == 2)
                side = 1;
            Battle *bt = Battle_Get();
            if (bt)
                BattleHud_ShowDamage(bt->hud, side, -1, 0xC, 0, 0, 0x4000);
        }
        if (battle->hitFlags)
            b.recovery = 1;
        if (r.addsEffect)
        {
            int zkd = b.effect0;
            if (BattleUnit_TryAddEffect(battle, zkd, b.effect1, b.effect2, b.effect3, b.effect4, b.effect5, unit->side, kv2801) && zkd == 9 && BattleUnit_IsServant(unit->servant))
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
            r.action = -1;
        else
            if (!((Bv *)&b)->v[0x20] && Any(battle, 0x18))
                b.hp = 0;
        if (aid == 0x22)
        {
            unit->damageTotal += b.mp;
            unit->hitFlags |= 0x20000;
        }
        else
            unit->damageTotal += b.hp;
        if (!((Bv *)&b)->v[0x20])
            AddC(unit->turnDamage, b.hp);
        if (((Bv *)&b)->v[0x20])
        {
            int d = Pos(b.hp), e = Pos(b.mp);
            Battle *bt = Battle_Get();
            if (bt)
                BattleHud_ShowRecovery(bt->hud, battle->side, d, e, 0xC, 0, 0, battle->hitFlags);
            battle->hitCount = 0;
            battle->damageTotal = 0;
            battle->hitFlags = 0;
            if (d > 0)
                BattleUnit_RefreshIdle(battle);
        }
        else
            if (ok && b.kind == 1 && Any(battle, 0x16))
            {
                int v = Skill_GetMpCost(b.skill, unit->actor, 1);
                Chara_AddMp(battle->actor, v);
                Battle *bt = Battle_Get();
                if (bt)
                    BattleHud_ShowRecovery(bt->hud, battle->side, -1, v, 0xC, 0, 0, 0);
                r.action = 8;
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
