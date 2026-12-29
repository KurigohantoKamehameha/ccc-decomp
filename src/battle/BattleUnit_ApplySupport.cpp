#include "game/action_funcs.h"
#include "game/battle_unit.h"
#include "game/battle.h"
#include "game/vec_copy.h"
#include "game/battle_hud_funcs.h"
#include "game/flag_funcs.h"
#include "game/skill_funcs.h"
#include "game/battle_funcs.h"
#include "game/chara_funcs.h"

struct R {
    int frame;
    BattleUnit *source;
    int sound, bone, effect, addsEffect, action;
    Pos3W v;
    unsigned char applies, mode;

    R(const R &o)
        : frame(o.frame), source(o.source), sound(o.sound), bone(o.bone), effect(o.effect), addsEffect(o.addsEffect),
          action(o.action), v(o.v), applies(o.applies), mode(o.mode)
    {
    }

    R() {}
};

extern "C" {
float BattleUnit_GetMagicDefenseMod(BattleUnit *);
int BattleUnit_GetDamageCut(BattleUnit *);
int BattleUnit_ApplyCure(BattleUnit *, int, int);
int BattleUnit_TryAddEffect(BattleUnit *, int, int, int, int, int, int, int, bool);
int BattleUnit_IsServant(BattleUnit *);
int BattleUnit_PlayVoice(BattleUnit *, int, int);
void BattleUnit_RefreshIdle(BattleUnit *);
void BattleUnit_PlayHitEffect(BattleUnit *);
void BattleUnit_StartHitEffect(BattleUnit *, R);
}

inline void AddC(int &a, int v)
{
    a += v;
}

inline bool Bt(const int (*f)[3], int i, int n)
{
    int w, k;
    Flag_Split(n, &w, &k);
    return (f[i][w] & (1 << k)) != 0;
}

inline bool Any(BattleUnit *unit, int f)
{
    int n = 0;
    for (int i = 0; i < 7; i++)
        if (Bt((const int (*)[3])((int *)&unit->effects), i, f))
            n++;
    return n > 0;
}

struct ActionBytes {
    unsigned char v[0x44];
};

inline int SetPos(int v)
{
    int r = -1;
    if (v > 0)
        r = v;
    return r;
}

extern "C" void BattleUnit_ApplySupport(BattleUnit *unit, BattleUnit *battle, R r, Action action)
{
    unsigned int kv2801 = 1u;
    if (r.applies) {
        Actor *x = unit->actor, *y = battle->actor;
        action.resistance = BattleUnit_GetMagicDefenseMod(battle);
        action.defense = BattleUnit_GetDamageCut(battle);
        int aid = -1;
        unsigned char ok = Action_Apply(x, y, &action, &aid);
        if (BattleUnit_ApplyCure(battle, aid, action.effects[5])) {
            int side = 0;
            if (battle->side == 0 || battle->side == 2)
                side = 1;
            Battle *bt = Battle_Get();
            if (bt)
                BattleHud_ShowDamage(bt->hud, side, -1, 0xC, 0, 0, 0x4000);
        }
        if (battle->hitFlags)
            action.recovery = 1;
        if (r.addsEffect) {
            int zkd = action.effects[0];
            if (BattleUnit_TryAddEffect(battle, zkd, action.effects[1], action.effects[2], action.effects[3],
                    action.effects[4], action.effects[5], unit->side, kv2801) &&
                zkd == 9 && BattleUnit_IsServant(unit->servant))
                BattleUnit_PlayVoice(unit->servant, 0x16, 0);
            if (aid == 0xB) {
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
        else if (!((ActionBytes *)&action)->v[0x20] && Any(battle, 0x18))
            action.hp = 0;
        if (aid == 0x22) {
            unit->damageTotal += action.mp;
            unit->hitFlags |= 0x20000;
        } else
            unit->damageTotal += action.hp;
        if (!((ActionBytes *)&action)->v[0x20])
            AddC(unit->turnDamage, action.hp);
        if (((ActionBytes *)&action)->v[0x20]) {
            int d = SetPos(action.hp), e = SetPos(action.mp);
            Battle *bt = Battle_Get();
            if (bt)
                BattleHud_ShowRecovery(bt->hud, battle->side, d, e, 0xC, 0, 0, battle->hitFlags);
            battle->hitCount = 0;
            battle->damageTotal = 0;
            battle->hitFlags = 0;
            if (d > 0)
                BattleUnit_RefreshIdle(battle);
        } else if (ok && action.source.kind == ACTION_SOURCE_SKILL && Any(battle, 0x16)) {
            int v = Skill_GetMpCost(action.source.skill, unit->actor, 1);
            Chara_AddMp(battle->actor, v);
            Battle *bt = Battle_Get();
            if (bt)
                BattleHud_ShowRecovery(bt->hud, battle->side, -1, v, 0xC, 0, 0, 0);
            r.action = 8;
            BattleUnit_PlayHitEffect(battle);
            unit->hitFlags |= 1;
        }
        int k = unit->side;
        if ((k == 2 && battle->side == 0) || (k == 3 && battle->side == 1)) {
            if (BattleUnit_IsServant(battle))
                BattleUnit_PlayVoice(battle, 0x14, 0);
        }
    }
    BattleUnit_StartHitEffect(battle, r);
}
