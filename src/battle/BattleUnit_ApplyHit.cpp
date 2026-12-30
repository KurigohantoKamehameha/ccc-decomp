#include "game/battle_movement.h"
#include "game/vec_copy.h"
#include "game/atk_data_funcs.h"
#include "game/battle_hud_funcs.h"
#include "game/hit_effects_funcs.h"
#include "game/flag_funcs.h"
#include "game/battle_unit_funcs.h"
#include "game/battle_cmd_funcs.h"
#include "game/battle_funcs.h"
#include "game/chara_funcs.h"

inline int Clamp(const int &value, const int &low, const int &high)
{
    return value < low ? low : high < value ? high : value;
}

inline void AddCharge(BattleUnit *unit, int amount)
{
    if (unit->chargeLevel < 10) {
        unit->chargeLevel += amount;
        unit->chargeLevel = Clamp(unit->chargeLevel, 0, 6);
    }
}

inline bool HasEffect(EffectGroup *groups, int group, int effect)
{
    int word, bit;
    Flag_Split(effect, &word, &bit);
    return (groups[group].flags[word] & (1 << bit)) != 0;
}

inline bool HasEffectInAnyGroup(EffectGroup *groups, int effect)
{
    int count = 0;
    for (int i = 0; i < 7; i++)
        if (HasEffect(groups, i, effect))
            count++;
    return count > 0;
}

inline int GetHand(const BattleSide *sides, int side, int slot)
{
    return sides[side].cmd[slot];
}

int BattleUnit_ApplyHit(BattleUnit *unit, UnitHit hit, bool halved)
{
    int action = hit.action;
    if (halved) {
        int lead = Chara_GetAgility(hit.source->actor);
        lead -= Chara_GetAgility(unit->actor);
        if (lead >= 0)
            hit.damage = (int)((float)hit.damage * 9.0f * 0.125f);
        hit.damage = (int)((float)hit.damage * 0.5f);
    }
    HitEffects effects;
    effects.source = hit.source;
    effects.target = unit;
    effects.slot = hit.cmdKind;
    HitEffects_Collect(&effects);
    if (effects.stun.count > 0) {
        int power = effects.stun.values[0] + effects.stun.values[1];
        int kind = 9, cmd = 0, who = 1, ex = 0;
        BattleUnit_TryAddEffect(
            unit, kind, power, cmd, who, effects.stun.turns[0] + effects.stun.turns[1], ex, hit.source->side, true);
    }
    if (effects.effect15.count > 0) {
        int power = effects.effect15.values[0] + effects.effect15.values[1];
        int kind = 8, cmd = 0, who = 0, ex = 0;
        BattleUnit_TryAddEffect(unit, kind, power, cmd, who, effects.effect15.turns[0] + effects.effect15.turns[1], ex,
            hit.source->side, true);
    }
    if (effects.charge.count > 0) {
        if (hit.source) {
            AddCharge(hit.source, effects.charge.turns[0] + effects.charge.turns[1]);
        }
    }
    if (effects.effect17.count > 0) {
        int power = effects.effect17.values[0] + effects.effect17.values[1];
        int kind = 0x16, cmd = 0, who = 1, n = 2;
        BattleUnit_TryAddEffect(unit, kind, power, cmd, who, n, effects.effect17.turns[0] + effects.effect17.turns[1],
            hit.source->side, true);
    }
    if (effects.hpDrain.count > 0) {
        int n = (int)((float)(hit.damage * (effects.hpDrain.turns[0] + effects.hpDrain.turns[1])) / 100.0f);
        Chara_AddHp(hit.source->actor, n);
        Battle *b = Battle_Get();
        if (b)
            BattleHud_ShowRecovery(b->hud, hit.source->side, n, -1, 12, 0, 0, 0);
    }
    int mp = 0;
    if (effects.mpDrain.count > 0) {
        int n = (int)((float)(hit.damage * (effects.mpDrain.turns[0] + effects.mpDrain.turns[1])) / 100.0f);
        Chara_AddMp(hit.source->actor, n);
        mp = n;
        Battle *b = Battle_Get();
        if (b)
            BattleHud_ShowRecovery(b->hud, hit.source->side, -1, n, 12, 0, 0, 0);
    }
    if (effects.effect34.count > 0) {
        int power = effects.effect34.values[0] + effects.effect34.values[1];
        int kind = 0x11, cmd = 0, who = 0, n = 2;
        BattleUnit_TryAddEffect(unit, kind, power, cmd, who, n, effects.effect34.turns[0] + effects.effect34.turns[1],
            hit.source->side, true);
    }
    Battle *b = Battle_Get();
    if (b) {
        int id = -1;
        if (hit.source)
            id = hit.source->actionAtk;
        int e1 = AtkData_Get02(id), e2 = AtkData_Get04(id), e3 = AtkData_Get06(id), e4 = AtkData_Get08(id),
            e5 = AtkData_Get0A(id), e6 = AtkData_Get0C(id);
        int hitKind = BattleCmd_GetHitKind(GetHand(b->side, unit->side, b->actionIdx));
        bool applies = false;
        if (e3 == 1 && hitKind == 2)
            applies = true;
        else if (e3 == 2 && hitKind == 1)
            applies = true;
        else if (e3 == 3 && hitKind == 3)
            applies = true;
        else if (e3 == 0)
            applies = true;
        if (applies && hit.source)
            BattleUnit_TryAddEffect(unit, e1, e2, e3, e4, e5, e6, hit.source->side, true);
    }
    if (HasEffectInAnyGroup(unit->effects, 0x18)) {
        hit.damage = mp = 0;
        if (hit.source)
            hit.source->hitFlags |= 0x10000;
    }
    int damage = hit.damage;
    if (hit.source) {
        hit.source->damageTotal += damage;
        hit.source->turnDamage += damage;
    }
    BattleUnit_ApplyHpMpLoss(unit, damage, mp);
    if (Chara_GetHp(unit->actor) <= 0)
        unit->reactFlags = 0;
    else if (hit.source) {
        hit.source->SetCond(1);
        if (hit.source->HasCond(2)) {
            hit.source->ClearCond(2);
        }
        if (hit.source->HasCond(64)) {
            hit.source->ClearCond(64);
            hit.source->SetCond(2);
        }
        if (b && Battle_GetChain(b) > 0)
            hit.source->SetCond(4);
    }
    bool any = HasEffectInAnyGroup(unit->effects, 0x16);
    if (action != -1) {
        if (any) {
            action = 8;
            hit.action = action;
            BattleUnit_PlayHitEffect(unit);
            if (hit.source)
                hit.source->hitFlags |= 1;
        } else
            unit->reactFlags |= 1;
    }
    HitEffectParams params;
    params.sound = hit.sound;
    params.bone = hit.bone;
    params.effect = hit.effect;
    BattleUnit_StartHitEffect(unit, params);
    if (action != -1 && unit->HasReact(2)) {
        params.sound = hit.sound;
        params.bone = 7;
        params.effect = 0x100700A;
        BattleUnit_StartHitEffect(unit, params);
        unit->reactFlags &= ~2;
        if (hit.source)
            hit.source->hitFlags |= 2;
    }
    return action;
}
