#include "game/ref.h"
#include "game/addr.h"
#include "game/force_inline.h"
#include "game/actor.h"
#include "game/actor_contributions.h"
#include "game/atk_data_funcs.h"
#include "game/battle.h"
#include "game/battle_cmd_funcs.h"
#include "game/battle_effect_funcs.h"
#include "game/battle_funcs.h"
#include "game/battle_hud_funcs.h"
#include "game/battle_movement.h"
#include "game/battle_skills.h"
#include "game/battle_unit.h"
#include "game/battle_unit_funcs.h"
#include "game/cam_bank_funcs.h"
#include "game/chara_funcs.h"
#include "game/chara_ids.h"
#include "game/damage_funcs.h"
#include "game/flag_funcs.h"
#include "game/hit_effect_params.h"
#include "game/hit_effects_funcs.h"
#include "game/list_funcs.h"
#include "game/mem_funcs.h"
#include "game/model_funcs.h"
#include "game/motion_pak_funcs.h"
#include "game/param_funcs.h"
#include "game/rng.h"
#include "game/skill_data_funcs.h"
#include "game/skill_funcs.h"
#include "game/unit_events.h"
#include "game/unit_pattern_funcs.h"
#include "game/uv_anim_data_funcs.h"
#include "game/vec_copy.h"

struct Unit;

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
    REF(Unit) foe;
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
    inline void Clear(int i, int j);

    void AddDamage(const int &v)
    {
        damageTotal += v;
        turnDamage += v;
    }

    void AddGauge(int v)
    {
        damageTotal += v;
        hitFlags |= HIT_MP_DAMAGE;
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

inline bool HasEffectBit(const int (*f)[3], int i, int flag)
{
    int word, bit;
    Flag_Split(flag, &word, &bit);
    return (f[i][word] & (1 << bit)) != 0;
}

inline bool HasEffectInGroups(Unit *unit, int flag)
{
    int count = 0;
    for (int i = 0; i < 7; i++)
        if (HasEffectBit(unit->effects.v, i, flag))
            count++;
    return count > 0;
}

inline void Unit::Clear(int slot, int id)
{
    int word, bit;
    Flag_Split(id, &word, &bit);
    effects.v[slot][word] &= ~(1 << bit);
    aD50[slot][id] = 0;
    a97C[slot][id] = 0;
    a5A8[slot][id] = 0;
    a1D4[slot][id] = 0;
}

inline bool Has(int flags, int mask)
{
    return (flags & mask) != 0;
}

inline void SetCrit(SkillParams *skillParams, const Unit *unit)
{
    skillParams->reduction = unit->state == 8 ? 2 : 0;
}

FORCE_INLINE void SetSkillPower(BattleUnit *unit, BattleUnit *target, SkillParams &params, int kind)
{
    if (kind == 0xF || kind == 0x20) {
        int power = SkillData_Get10(params.id);
        int magic = Chara_GetMagic(unit->actor);
        float charge = unit->chargeLevel < 7 ? (float)Min(unit->chargeLevel, 5) : 10.0f;
        params.multiplier = (float)power * (charge * ((float)magic / 255.0f * 15.0f + 5.0f) + 100.0f) / 100.0f / 100.0f;
    } else if (kind == 0x10) {
        int power = SkillData_Get10(params.id);
        int side = unit->side;
        int used = 0;
        if (side == 0 || side == 1) {
            Battle *battle = Battle_Get();
            if (battle) {
                for (int i = 0; i < battle->actionIdx; i++)
                    used += ((Sides *)battle->side)->Get(side, i);
            }
        }
        params.multiplier = ((float)power + (float)(power * used) / 10.0f) / 100.0f;
    } else if (kind == 0x13) {
        int power = SkillData_Get10(params.id);
        int maxHp = Chara_GetMaxHp(unit->actor);
        int hp = Chara_GetHp(unit->actor);
        params.multiplier = (float)(power + power * (maxHp - hp) / maxHp) / 100.0f;
    } else if (kind == 0x14) {
        Battle *battle = Battle_Get();
        if (battle)
            params.startHp = ((Sides *)battle->side)->F4(((Unit *)target)->side);
    } else if (kind == 0x18) {
        ((Unit *)unit)->Mark(0x10);
        ((Unit *)target)->Clear(0, 0x14);
    } else if (kind == 0x1C) {
        int power = SkillData_Get10(params.id);
        ((Unit *)unit)->AddCombo(power);
    }
}

static inline void AddSkillEffect(
    BattleUnit *unit, BattleUnit *target, const HitEffectParams &params, const SkillParams &skill, const int &kind)
{
    if (params.addsEffect) {
        int c1 = SkillData_Get12(skill.id), c2 = SkillData_Get14(skill.id), c3 = SkillData_Get1E(skill.id),
            c4 = SkillData_Get20(skill.id), c5 = SkillData_Get22(skill.id);
        BattleUnit_TryAddEffect(target, c1, c2, c3, c4, c5, SkillData_Get24(skill.id), unit->side, true);
        if (kind == 0xB && skill.id != 0x24) {
            int side = 0;
            if (target->side == 0 || target->side == 2)
                side = 1;
            Battle *battle = Battle_Get();
            if (battle)
                BattleHud_ShowDamage(battle->hud, side, -1, 0xC, 0, 0, unit->hitFlags);
        }
        if (skill.id == 0x24)
            unit->foe->hitFlags |= HIT_NO_EFFECT;
    }
}

FORCE_INLINE void MarkSkillHit(
    BattleUnit *unit, BattleUnit *target, HitEffectParams &effect, const SkillParams &params, const bool &lands)
{
    if (params.crit)
        ((Unit *)unit)->Mark(HIT_CRITICAL);
    if (params.id == 0x199 && Has(target->ailmentFlags, AILMENT_POISON)) {
        ((Unit *)target)->GrowStack();
    }
    if (lands && HasEffectInGroups((Unit *)target, 0x16)) {
        int mpCost = Skill_GetMpCost(params.id, unit->actor, 1);
        Chara_AddMp(target->actor, mpCost);
        Battle *battle = Battle_Get();
        if (battle)
            BattleHud_ShowRecovery(battle->hud, target->side, -1, mpCost, 0xC, 0, 0, 0);
        effect.action = 8;
        BattleUnit_PlayHitEffect(target);
        ((Unit *)unit)->Mark(HIT_SHIELDED);
    }
}

extern "C" {
extern void BattleUnit_ApplySkill(BattleUnit *unit, BattleUnit *target, HitEffectParams r, SkillParams a)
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
        Addr x = ((Unit *)unit)->actor, y = ((Unit *)target)->actor;
        a.magicAttackMod = BattleUnit_GetMagicAttackMod(unit);
        a.magicDefenseMod = BattleUnit_GetMagicDefenseMod(target);
        a.attackMod = BattleUnit_GetAttackMod(unit, 0);
        a.defenseMod = BattleUnit_GetDefenseMod(target);
        a.critMod = BattleUnit_GetCritMod(unit);
        a.targetCritMod = BattleUnit_GetCritMod(target);
        a.damageCut = BattleUnit_GetDamageCut(target);
        int k24 = SkillData_Get24(a.id);
        bool b1 = false;
        SetSkillPower(unit, target, a, kind);
        if (kind == 0x14 || kind == 0x15 || kind == 0x18 || kind == 0x1E || kind == 0x1F || kind == 0x20 ||
            kind == 0x21) {
            if (a.reduction) {
                a.reduction = 0;
                b1 = true;
            }
        }
        bool ok = Skill_Apply((void *)x, (void *)y, &a, &kind);
        if (kind == 0x25 && a.hp > 0) {
            int h = (int)(float)a.hp;
            Chara_AddHp((Actor *)x, h);
            Battle *b = Battle_Get();
            if (b)
                BattleHud_ShowRecovery(b->hud, unit->side, h, -1, 0xC, 0, 0, 0);
        }
        if (kind == 0x26) {
            if (BattleUnit_StealBuffs(target, unit))
                ((Unit *)unit)->Mark(0x4000);
        } else if (kind == 0x27)
            k24 = 2;
        if (BattleUnit_ApplyCure(target, kind, k24)) {
            if (kind == 0x27)
                ((Unit *)unit)->Mark(0x4000);
            else {
                int side = 0;
                if (target->side == 0 || target->side == 2)
                    side = 1;
                Battle *b = Battle_Get();
                if (b)
                    BattleHud_ShowDamage(b->hud, side, -1, 0xC, 0, 0, 0x4000);
            }
        }
        AddSkillEffect(unit, target, r, a, kind);
        if (!ok)
            r.action = -1;
        if (HasEffectInGroups((Unit *)target, 0x18) && !b2) {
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
            BattleUnit_ReactToHit(target);
            ((Unit *)unit)->Mark(HIT_SHIELDED);
        } else if (b1) {
            HitEffectParams q;
            q.sound = -1;
            q.bone = 7;
            q.effect = 0x100700A;
            BattleUnit_StartHitEffect(target, q);
            target->reactFlags &= ~UNIT_REACT_GUARD;
            ((Unit *)unit)->Mark(HIT_BREAKS_GUARD);
        }
        MarkSkillHit(unit, target, r, a, ok);
    } else if (a.reduction)
        r.action = -1;
    if (HasEffectInGroups((Unit *)target, 0x18) && !b2)
        r.action = -1;
    if (a.reduction && !b0)
        r.action = -1;
    BattleUnit_StartHitEffect(target, r);
}
}

void BattleUnit_ClearHits(BattleUnit *unit)
{
    List_ClearNoFail_0899EFF8((ListHead *)&unit->pendingEntries);
    List_ClearNoFail_0899FA78((ListHead *)&unit->messages);
}

int BattleUnit_HasAtk(BattleUnit *unit, int slot)
{
    int has = 0;
    if (BattleUnit_GetAtkId(unit, slot) != -1)
        has = 1;
    return has;
}

typedef struct BattleScript BattleScript;

int BattleUnit_GetAtkForAction(BattleUnit *unit, int action)
{
    int result = -1;
    int slot = result;
    switch (action) {
    case 9:
        slot = 5;
        break;
    case 10:
        slot = 6;
        break;
    case 11:
        slot = 7;
        break;
    case 12:
        slot = 0;
        break;
    case 13:
        slot = 1;
        break;
    case 14:
        slot = 2;
        break;
    case 15:
        slot = 8;
        break;
    case 16:
        slot = 9;
        break;
    case 17:
        slot = 10;
        break;
    case 18:
        slot = 3;
        break;
    case 19:
        slot = 4;
        break;
    }
    if (slot != -1) {
        result = BattleUnit_GetAtkId(unit, slot);
    }
    return result;
}

typedef struct Record {
    REF(void) model;
    REF(void) resource;
} Record;

typedef struct Holder {
    char pad[8];
    REF(Record) record;
} Holder;

typedef struct RelocateModelsUnit {
    char pad[0x3F0];
    int state;
    char gap[0x4E8];
    REF(Holder) holder;
} RelocateModelsUnit;

void BattleUnit_RelocateModels(BattleUnit *unit)
{
    if (unit->actor) {
        Model_Relocate((Model *)(&((RelocateModelsUnit *)unit->actor)->state));
        if (((RelocateModelsUnit *)unit->actor)->holder->record->resource)
            MotionPak_Relocate((MotionPak *)(((RelocateModelsUnit *)unit->actor)->holder->record->resource));
    }
    if (unit->camBank)
        CamBank_Relocate((CamBank *)AS_POINTER(unit->camBank));
    if (unit->prop) {
        Model_Relocate((Model *)(*(REF(void) *)((Record *)AS_POINTER(unit->prop))->model));
        if (unit->kind == CHARA_KIARA)
            UvAnimData_Relocate((UvAnimData *)((char *)((Record *)AS_POINTER(unit->prop))->model + 0x24));
        Record *record = (Record *)AS_POINTER(unit->prop);
        if (*(unsigned int *)((char *)record + 4))
            MotionPak_Relocate((MotionPak *)record->resource);
    }
}

int BattleUnit_GetAtkId(BattleUnit *unit, int idx)
{
    int r = -1;
    short *a = 0;
    short *b = 0;
    switch (Chara_GetKind(unit->actor)) {
    case 1:
        a = unit->actor->skillTable;
        break;
    case 2:
        b = unit->actor->skillTable;
        break;
    }
    if (!a && !b)
        return -1;
    switch (idx) {
    case 0:
        if (a && a[0] != -1)
            r = a[0];
        else if (b && b[0] != -1)
            r = b[0];
        break;
    case 1:
        if (a && a[1] != -1)
            r = a[1];
        else if (b && b[1] != -1)
            r = b[1];
        break;
    case 2:
        if (a && a[2] != -1)
            r = a[2];
        else if (b && b[2] != -1)
            r = b[2];
        break;
    case 3:
        if (a && a[3] != -1)
            r = a[3];
        else if (b && b[3] != -1)
            r = b[3];
        break;
    case 4:
        if (a && a[4] != -1)
            r = a[4];
        else if (b && b[4] != -1)
            r = b[4];
        break;
    case 5:
        if (a && a[5] != -1)
            r = a[5];
        else if (b && b[5] != -1)
            r = b[5];
        break;
    case 6:
        if (a && a[6] != -1)
            r = a[6];
        else if (b && b[6] != -1)
            r = b[6];
        break;
    case 7:
        if (a && a[7] != -1)
            r = a[7];
        else if (b && b[7] != -1)
            r = b[7];
        break;
    case 8:
        if (a && a[8] != -1)
            r = a[8];
        else if (b && b[8] != -1)
            r = b[8];
        break;
    case 9:
        if (a && a[9] != -1)
            r = a[9];
        else if (b && b[9] != -1)
            r = b[9];
        break;
    case 10:
        if (a && a[10] != -1)
            r = a[10];
        else if (b && b[10] != -1)
            r = b[10];
        break;
    default:
        r = -1;
        break;
    }
    return r;
}

int BattleUnit_Mp(int side)
{
    Battle *battle = Battle_Get();
    if (!battle) {
        return 0;
    }
    BattleUnit *unit = Battle_UnitAt(battle->units, side);
    if (!unit) {
        return 0;
    }
    Addr actor = (Addr)unit->actor;
    int cost = Battle_GetCmdMpCost(battle, side, battle->actionIdx);
    int mp = Chara_GetMp((Actor *)actor);
    BattleSide *sides = battle->side;
    return cost + (mp - sides[side].mpUsed);
}

float BattleUnit_MpPercent(int side)
{
    Battle *battle = Battle_Get();
    if (battle) {
        BattleUnit *unit = Battle_UnitAt(battle->units, side);
        if (unit) {
            Addr actor = (Addr)unit->actor;
            int mp = BattleUnit_Mp(side);
            if (mp <= 0 || Chara_GetMaxMp((Actor *)actor) <= 0)
                return 0.0f;
            return (float)mp / (float)Chara_GetMaxMp((Actor *)actor) * 100.0f;
        }
    }
    return 0.0f;
}

struct Flags {
    unsigned int w[3];

    bool Has(int k) const
    {
        int q, r;
        Flag_Split(k, &q, &r);
        return (w[q] & (1 << r)) != 0;
    }
};

inline bool HasFlagAt(const Flags *flags, int slot, int flag)
{
    int word, bit;
    Flag_Split(flag, &word, &bit);
    return (flags[slot].w[word] & (1 << bit)) != 0;
}

inline bool Has(const Flags *flags, int k)
{
    int q, r;
    Flag_Split(k, &q, &r);
    return (flags->w[q] & (1 << r)) != 0;
}

inline bool Get(const Flags *flags, int word, int bit)
{
    return (flags->w[word] & (1 << bit)) != 0;
}

inline const Flags *At(const Flags *flags, int index)
{
    return flags + index;
}

inline bool HasEffectFlag(const BattleUnit *unit, int slot, int flag)
{
    int word, bit;
    Flag_Split(flag, &word, &bit);
    return Get(&((Flags *)unit->effects)[slot], word, bit);
}

inline int CountActiveEffects(const BattleUnit *self)
{
    int count = 0;
    for (int i = 0; i < 35; i++) {
        for (int group = 0; group < 7; group++) {
            if (HasEffectFlag(self, group, i)) {
                count++;
                break;
            }
        }
    }
    return count;
}

#define COND_ROW(cond, value)                                                                                          \
    case cond:                                                                                                         \
        holds = value;                                                                                                 \
        break;

static inline unsigned int CountStatuses(BattleUnit *unit)
{
    unsigned int count = 0;
    if (BattleUnit_HasEffectOp(unit, 5))
        count = 1;
    if (BattleUnit_HasEffectOp(unit, 6))
        count++;
    if (BattleUnit_HasEffectOp(unit, 7))
        count++;
    if (BattleUnit_HasEffectOp(unit, 8))
        count++;
    return count;
}

static inline int CountEffects(BattleUnit *unit, int stat)
{
    int count = 0;
    for (int i = 0; i < 35; i++) {
        if (HasFlagAt(((Flags *)unit->effects), stat, i))
            count++;
    }
    return count;
}

bool BattleUnit_CheckPatternCond(BattleUnit *unit, int type, int kind)
{
    Battle *battle = (Battle_Get());
    if (battle == 0)
        return 0;
    bool holds = false;
    Actor *masterActor = unit->master ? unit->master->actor : 0;
    BattleUnit *foe = unit->foe;
    Actor *actor = masterActor;
    Actor *foeActor = foe ? foe->actor : 0;
    switch (type) {
        COND_ROW(0x0, true)
        COND_ROW(0x1, Chara_GetHpPercent(unit->actor) <= 25.0f)
        COND_ROW(0x2, Chara_GetHpPercent(unit->actor) <= 50.0f)
        COND_ROW(0x3, Chara_GetHpPercent(unit->actor) >= 51.0f)
        COND_ROW(0x4, Chara_GetMpPercent(unit->actor) == 100.0f)
        COND_ROW(0x5, Chara_GetMpPercent(unit->actor) >= 75.0f)
        COND_ROW(0x6, Chara_GetMpPercent(unit->actor) >= 50.0f)
        COND_ROW(0x7, Chara_GetMpPercent(unit->actor) >= 25.0f)
        COND_ROW(0x8, actor && Chara_GetMpPercent(actor) == 100.0f)
        COND_ROW(0x9, actor && Chara_GetMpPercent(actor) >= 75.0f)
        COND_ROW(0xa, actor && Chara_GetMpPercent(actor) >= 50.0f)
        COND_ROW(0xb, actor && Chara_GetMpPercent(actor) >= 25.0f)
        COND_ROW(0xc, unit->ailmentFlags != 0)
        COND_ROW(0xd, foe->ailmentFlags != 0)
        COND_ROW(0xe, battle->actionCount >= 0x48)
        COND_ROW(0xf, battle->actionCount >= 0x24)
        COND_ROW(0x10, battle->actionCount >= 0x12)
        COND_ROW(0x11, battle->actionCount < 0x12)
        COND_ROW(0x19, !battle->HasFlags(8))
        COND_ROW(0x1a, battle->HasFlags(8))
        COND_ROW(0x1b, battle->turn + 1 == kind)
        COND_ROW(0x1c, (battle->turn + 1) % kind == 0)
        COND_ROW(0x1d, (battle->turn + 1) % kind == 1)
        COND_ROW(0x1e, (battle->turn + 1) % kind == 2)
        COND_ROW(0x1f, (battle->turn + 1) % kind == 3)
        COND_ROW(0x20, (battle->turn + 1) % kind == 4)
        COND_ROW(0x21, (battle->turn + 1) % kind == 5)
        COND_ROW(0x34, (battle->turn + 1) % kind == 6)
        COND_ROW(0x35, (battle->turn + 1) % kind == 7)
        COND_ROW(0x36, (battle->turn + 1) % kind == 8)
        COND_ROW(0x37, (battle->turn + 1) % kind == 9)
        COND_ROW(0x22, battle->turn + 1 >= kind)
        COND_ROW(0x23, Chara_GetHpPercent(unit->actor) <= (float)kind)
        COND_ROW(0x24, Chara_GetHpPercent(unit->actor) > (float)kind)
    case 0x25:
        if (kind >= 0 && kind < 7) {
            int count = CountEffects(unit, kind);
            holds = count > 0;
        }
        break;
    case 0x26:
        if (kind >= 0 && kind < 7) {
            int count = CountEffects(unit, kind);
            holds = count < 1;
        }
        break;
        COND_ROW(0x27, BattleUnit_HasEffectOp(unit, kind))
        COND_ROW(0x28, !BattleUnit_HasEffectOp(unit, kind))
    case 0x29: {
        int id = UnitPattern_GetPriority(kind);
        for (int i = 0; i < 6; i++) {
            if (battle->Side(unit->side).lastCmds[i] == id && battle->Side(unit->side).prevSkillUsed[i]) {
                holds = true;
                break;
            }
        }
    } break;
    case 0x2a: {
        holds = true;
        int id = UnitPattern_GetPriority(kind);
        for (int i = 0; i < 6; i++) {
            if (battle->Side(unit->side).lastCmds[i] == id && battle->Side(unit->side).prevSkillUsed[i]) {
                holds = false;
                break;
            }
        }
    } break;
        COND_ROW(0x2b, unit->houguUses == 0)
        COND_ROW(0x2c, Chara_GetHpPercent(foeActor) <= (float)kind)
        COND_ROW(0x2d, Chara_GetHpPercent(foeActor) > (float)kind)
    case 0x2e: {
        int count = CountActiveEffects(foe);
        holds = count >= kind;
    } break;
        COND_ROW(0x2f, BattleUnit_HasEffectOp(foe, kind))
    case 0x30:
        switch (kind) {
            COND_ROW(1, BattleUnit_HasEffectOp(foe, 5))
            COND_ROW(2, BattleUnit_HasEffectOp(foe, 6))
            COND_ROW(3, BattleUnit_HasEffectOp(foe, 7))
            COND_ROW(4, BattleUnit_HasEffectOp(foe, 8))
        }
        break;
    case 0x31:
        switch (kind) {
            COND_ROW(1, !BattleUnit_HasEffectOp(foe, 5))
            COND_ROW(2, !BattleUnit_HasEffectOp(foe, 6))
            COND_ROW(3, !BattleUnit_HasEffectOp(foe, 7))
            COND_ROW(4, !BattleUnit_HasEffectOp(foe, 8))
        }
        break;
    case 0x3b:
    case 0x3c:
    case 0x3d: {
        unsigned int count = CountStatuses(foe);
        if (type == 0x3b)
            holds = (int)count >= kind;
        else if (type == 0x3c)
            holds = (int)count <= kind;
        else if (type == 0x3d)
            holds = kind == count;
        break;
    }
    case 0x32:
        for (int i = 0; i < 6; i++) {
            if (battle->Side(foe->side).lastCmds[i] == 0x20) {
                holds = true;
                break;
            }
        }
        break;
        COND_ROW(0x33, BattleUnit_HasEffectOp(foe, 5) && BattleUnit_HasEffectOp(foe, 6) &&
                           BattleUnit_HasEffectOp(foe, 7) && BattleUnit_HasEffectOp(foe, 8))
        COND_ROW(0x38, unit->houguUses >= kind)
        COND_ROW(0x39, unit->houguUses <= kind)
        COND_ROW(0x3a, unit->houguUses == kind)
        COND_ROW(0x3e, unit->chargeLevel <= kind)
        COND_ROW(0x3f, unit->chargeLevel > kind)
    default:
        holds = false;
        break;
    }
    return holds;
}

#undef COND_ROW

#undef COND_ROW

void BattleUnit_ApplyHpMpLoss(BattleUnit *unit, int hp, int mp)
{
    if (HasEffect((Effects *)unit->effects, 24)) {
        hp = 0;
        mp = 0;
    }
    Chara_AddHp(unit->actor, (int)(0u - hp));
    Chara_AddMp(unit->actor, (int)(0u - mp));
}

static inline int SumForSlot(BattleUnit *unit, int mode, int kind)
{
    Contributions group;
    unsigned int sum = 0;
    group.count = 0;
    int slot = 0;
    do {
        group.sources[slot] = 0;
        group.values[slot] = 0;
        ++slot;
    } while (slot < 2);
    group.count = BattleUnit_GetEffects(unit, group.values, group.sources, mode, kind);
    int index = 0;
    if (index < group.count) {
        do {
            sum += group.values[index];
            ++index;
        } while (index < group.count);
    }
    return (int)sum;
}

float BattleUnit_GetAttackMod(BattleUnit *attacker, int mode)
{
    BattleUnit *unit = attacker;
    unsigned int flat = SumForSlot(unit, mode, 0);
    unsigned int bonus = SumForSlot(unit, mode, 1);
    unsigned int extra = SumForSlot(unit, mode, 9);
    unsigned int reduction = SumForSlot(unit, mode, 5);
    int skill25 = SumForSlot(unit, -1, 25);
    int bonus28 = SumForSlot(unit, -1, 28);
    int penalty = 0;
    if ((unsigned char)((unit->ailmentFlags & 0x20) != 0))
        penalty = unit->ailmentValue;
    int bonus32 = SumForSlot(unit, -1, 32);
    if (bonus32 <= 0)
        bonus32 = (0u - (bonus28 + skill25));
    unsigned int value = (bonus + flat);
    return (int)(value + extra - reduction + bonus32) + penalty * -0.125f;
}

float BattleUnit_GetDefenseMod(BattleUnit *unit)
{
    unsigned int base = SumContributions(unit, 2);
    unsigned int reduction = SumContributions(unit, 6);
    int extra25 = SumContributions(unit, 25);
    int extra28 = SumContributions(unit, 28);
    unsigned int extra32 = SumContributions(unit, 32);
    return (float)(int)((base - reduction) - ((unsigned int)extra28 + extra25 + extra32));
}

typedef struct GetCritModActor GetCritModActor;

typedef struct GetCritModContributions {
    int count;
    int values[2];
    int sources[2];
} GetCritModContributions;

float BattleUnit_GetCritMod(BattleUnit *unit)
{
    GetCritModActor *actor = (GetCritModActor *)unit;
    GetCritModContributions firstGroup;
    int first = 0;
    firstGroup.count = 0;
    int firstSlot = 0;
    do {
        firstGroup.sources[firstSlot] = 0;
        firstGroup.values[firstSlot] = 0;
        ++firstSlot;
    } while (firstSlot < 2);
    firstGroup.count = BattleUnit_GetEffects((BattleUnit *)actor, firstGroup.values, firstGroup.sources, -1, 4);
    int firstIndex = 0;
    if (firstIndex < firstGroup.count) {
        do {
            first += firstGroup.values[firstIndex];
            ++firstIndex;
        } while (firstIndex < firstGroup.count);
    }

    GetCritModContributions secondGroup;
    int second = 0;
    secondGroup.count = 0;
    int secondSlot = 0;
    do {
        secondGroup.sources[secondSlot] = 0;
        secondGroup.values[secondSlot] = 0;
        ++secondSlot;
    } while (secondSlot < 2);
    secondGroup.count = BattleUnit_GetEffects((BattleUnit *)actor, secondGroup.values, secondGroup.sources, -1, 8);
    int secondIndex = 0;
    if (secondIndex < secondGroup.count) {
        do {
            second += secondGroup.values[secondIndex];
            ++secondIndex;
        } while (secondIndex < secondGroup.count);
    }
    return (float)(first - second);
}

float BattleUnit_GetMagicAttackMod(BattleUnit *actor)
{
    int first = SumContributions(actor, 3);
    int second = SumContributions(actor, 10);
    unsigned int third = SumContributions(actor, 7);
    return (float)(int)((unsigned int)second + first - third);
}

float BattleUnit_GetMagicDefenseMod(BattleUnit *actor)
{
    int first = SumContributions(actor, 3);
    int second = SumContributions(actor, 11);
    unsigned int third = SumContributions(actor, 7);
    return (float)(int)((unsigned int)first - second - third);
}

typedef struct GetDamageCutActor GetDamageCutActor;

typedef struct GetDamageCutContributions {
    int count;
    int values[2];
    int sources[2];
} GetDamageCutContributions;

int BattleUnit_GetDamageCut(BattleUnit *unit)
{
    GetDamageCutActor *actor = (GetDamageCutActor *)unit;
    GetDamageCutContributions firstGroup;
    int first = 0;
    firstGroup.count = 0;
    int firstSlot = 0;
    do {
        firstGroup.sources[firstSlot] = 0;
        firstGroup.values[firstSlot] = 0;
        ++firstSlot;
    } while (firstSlot < 2);
    firstGroup.count = BattleUnit_GetEffects((BattleUnit *)actor, firstGroup.values, firstGroup.sources, 0, 0x16);
    int firstIndex = 0;
    if (firstIndex < firstGroup.count) {
        do {
            first += firstGroup.values[firstIndex];
            ++firstIndex;
        } while (firstIndex < firstGroup.count);
    }

    GetDamageCutContributions secondGroup;
    int second = 0;
    secondGroup.count = 0;
    int secondSlot = 0;
    do {
        secondGroup.sources[secondSlot] = 0;
        secondGroup.values[secondSlot] = 0;
        ++secondSlot;
    } while (secondSlot < 2);
    secondGroup.count = BattleUnit_GetEffects((BattleUnit *)actor, secondGroup.values, secondGroup.sources, 0, 0x17);
    int secondIndex = 0;
    if (secondIndex < secondGroup.count) {
        do {
            second += secondGroup.values[secondIndex];
            ++secondIndex;
        } while (secondIndex < secondGroup.count);
    }
    return first + second;
}

int BattleUnit_CanUseSkill(BattleUnit *unit, int skill, int slot)
{
    Battle *battle = Battle_Get();
    if (!battle)
        return 0;
    int allowed = 0;
    int fieldSlot = BattleEffect_GetFieldSlot();
    switch (SkillData_Get26(skill)) {
    case -1:
    case 0:
    case 1:
    case 2:
    case 11:
    case 12:
        allowed = 1;
        break;
    case 3:
        if (fieldSlot == 1)
            allowed = 1;
        break;
    case 4:
        if (unit->chargeLevel >= 2)
            allowed = 1;
        break;
    case 5:
        if (unit->chargeLevel >= 1)
            allowed = 1;
        break;
    case 6:
        if (unit->chargeLevel >= 3)
            allowed = 1;
        break;
    case 7:
        if (unit->chargeLevel >= 5)
            allowed = 1;
        break;
    case 8:
        if (Chara_GetHpPercent(unit->actor) <= 30.0f)
            allowed = 1;
        break;
    case 9:
        if (slot >= 0) {
            BattleSide *sides = battle->side;
            unsigned char *flags = sides[unit->side].skillUsed;
            if (flags[slot])
                allowed = 1;
            else {
                int *actions = battle->actions;
                if (actions[slot] == 2)
                    allowed = 1;
            }
        }
        break;
    case 10:
        if (unit->side == 0) {
            if (fieldSlot == 1)
                allowed = 1;
        } else if (unit->side == 1 && fieldSlot == 2) {
            allowed = 1;
        }
        break;
    }
    return allowed;
}

int BattleUnit_CheckCond(BattleUnit *battleUnit, int k)
{
    BattleUnit *unit = battleUnit;
    int r = 0;
    if (k == 0) {
        r = 1;
    } else if (k == 1 && (unit->condFlags & UNIT_COND_HIT)) {
        r = 1;
    } else if (k == 2 && unit->HasCond(UNIT_COND_CRITICAL_HIT)) {
        r = 1;
    } else if (k == 3 && unit->HasCond(UNIT_COND_CHAINED)) {
        r = 1;
    } else if (k == 5 && unit->HasCond(UNIT_COND_ACTION_LANDS)) {
        r = 1;
    } else if (k == 7 && unit->HasCond(UNIT_COND_CRITICAL_PENDING)) {
        r = 1;
    }
    return r;
}

inline BattleUnit *At(REF(BattleUnit) * u, int i)
{
    if (i < 0 || i >= 4)
        return 0;
    return u[i];
}

inline BattleUnit *FirstUnit(REF(BattleUnit) * u, int i)
{
    if (i < 0 || i >= 4)
        return 0;
    return *u;
}

void BattleUnit_GetTargets(BattleUnit *unit, int kind, REF(BattleUnit) * out)
{
    switch (kind) {
    case 0:
        *out = unit;
        break;
    case 1: {
        BattleUnit *foe = unit->foe;
        if (foe)
            *out = foe;
        break;
    }
    case 2: {
        if (unit->master)
            *out = unit->master;
        else {
            BattleUnit *servant = unit->servant;
            if (servant)
                *out = servant;
        }
        break;
    }
    case 3: {
        Battle *battle = Battle_Get();
        if (battle) {
            int i = 0;
            int count = 0;
            REF(BattleUnit) *targets = out;
            out = battle->units;
            for (; i < 4; i++, out++) {
                BattleUnit *candidate = FirstUnit(out, i);
                if (candidate && i != unit->side) {
                    targets[count] = candidate;
                    count++;
                }
            }
        }
        break;
    }
    case 4: {
        Battle *battle = Battle_Get();
        if (battle) {
            int i = 0;
            int count = 0;
            REF(BattleUnit) *targets = out;
            out = battle->units;
            for (; i < 4; i++, out++) {
                BattleUnit *target = FirstUnit(out, i);
                if (target && target->role == 2) {
                    targets[count] = target;
                    count++;
                }
            }
        }
        break;
    }
    case 5: {
        Battle *battle = Battle_Get();
        if (battle) {
            for (int i = 0; i < 4; i++) {
                BattleUnit *target = At(battle->units, i);
                if (target && (target->role == 1 || target->role == 3)) {
                    *out = target;
                    out++;
                }
            }
        }
        break;
    }
    }
}

void BattleUnit_InitHp(BattleUnit *unit)
{
    int scaledMaxHp = Chara_GetScaledMaxHp(unit->actor, 0);
    Chara_SetMaxHp(unit->actor, scaledMaxHp);
    Chara_FillHp(unit->actor, 0, 0);
}

typedef struct S1 S1;

struct S1 {
    int actor;
};

void BattleUnit_InitMp(BattleUnit *unit)
{
    int keep = 0;
    Actor *volatile actor = unit->actor;
    Chara_RecalcMaxMp(actor, keep);
}

unsigned int BattleUnit_ApplyCure(BattleUnit *unit, int effect, unsigned int mode)
{
    int cured = 0;
    unsigned int removed = 0;
    switch (effect) {
    case 6:
        cured = BattleUnit_CureAilments(unit, 0);
        break;
    case 7:
    case 8:
        cured = BattleUnit_CureAilments(unit, 1);
        break;
    case 9:
    case 39:
        removed = BattleUnit_RemoveBuffs(unit, mode);
        break;
    case 10:
        cured = BattleUnit_CureAilments(unit, 2);
        break;
    }
    if (cured)
        unit->hitFlags |= HIT_CURES;
    return removed;
}

float BattleUnit_GetHpPercent(const float &hp, const float &maxHp)
{
    if (hp < maxHp)
        return (hp / maxHp) * 100.0f;
    return 100.0f;
}

int HitEffects_Collect(HitEffects *effects)
{
    effects->hpDrain.count =
        BattleUnit_GetEffects(effects->source, effects->hpDrain.turns, effects->hpDrain.values, effects->slot, 0xC);
    effects->mpDrain.count =
        BattleUnit_GetEffects(effects->source, effects->mpDrain.turns, effects->mpDrain.values, effects->slot, 0xD);
    effects->stun.count =
        BattleUnit_GetEffects(effects->source, effects->stun.turns, effects->stun.values, effects->slot, 0xE);
    effects->effect15.count =
        BattleUnit_GetEffects(effects->source, effects->effect15.turns, effects->effect15.values, effects->slot, 0xF);
    effects->charge.count =
        BattleUnit_GetEffects(effects->source, effects->charge.turns, effects->charge.values, effects->slot, 0x10);
    effects->effect17.count =
        BattleUnit_GetEffects(effects->source, effects->effect17.turns, effects->effect17.values, effects->slot, 0x11);
    effects->effect34.count =
        BattleUnit_GetEffects(effects->source, effects->effect34.turns, effects->effect34.values, effects->slot, 0x22);
    return effects->effect34.count;
}

extern void BattleUnit_ReactToHit(BattleUnit *unit)
{
    HitEffectParams hit;
    hit.sound = 0x5E;
    hit.bone = 7;
    hit.effect = 0x1007000;
    BattleUnit_StartHitEffect(unit, hit);
    BattleUnit_PlayActionVoice(unit, 6);
}

inline int ApplyHitClamp(const int &value, const int &low, const int &high)
{
    return value < low ? low : high < value ? high : value;
}

inline void AddCharge(BattleUnit *unit, int amount)
{
    if (unit->chargeLevel < 10) {
        unit->chargeLevel += amount;
        unit->chargeLevel = ApplyHitClamp(unit->chargeLevel, 0, 6);
    }
}

inline bool ApplyHitHasEffect(EffectGroup *groups, int group, int effect)
{
    int word, bit;
    Flag_Split(effect, &word, &bit);
    return (groups[group].flags[word] & (1 << bit)) != 0;
}

inline bool HasEffectInAnyGroup(EffectGroup *groups, int effect)
{
    int count = 0;
    for (int i = 0; i < 7; i++)
        if (ApplyHitHasEffect(groups, i, effect))
            count++;
    return count > 0;
}

inline int GetHand(const BattleSide *sides, int side, int slot)
{
    return sides[side].cmd[slot];
}

static inline void AddAttackEffect(BattleUnit *unit, const UnitHit &hit, Battle *battle)
{
    if (battle) {
        int atkId = -1;
        if (hit.source)
            atkId = hit.source->actionAtk;
        int e1 = AtkData_Get02(atkId), e2 = AtkData_Get04(atkId), e3 = AtkData_Get06(atkId), e4 = AtkData_Get08(atkId),
            e5 = AtkData_Get0A(atkId), e6 = AtkData_Get0C(atkId);
        int hitKind = BattleCmd_GetHitKind(GetHand(battle->side, unit->side, battle->actionIdx));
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
}

static inline void MarkHitConditions(BattleUnit *unit, const UnitHit &hit, Battle *battle)
{
    if (Chara_GetHp(unit->actor) <= 0)
        unit->reactFlags = 0;
    else if (hit.source) {
        hit.source->SetCond(UNIT_COND_HIT);
        if (hit.source->HasCond(UNIT_COND_CRITICAL_HIT)) {
            hit.source->ClearCond(UNIT_COND_CRITICAL_HIT);
        }
        if (hit.source->HasCond(UNIT_COND_CRITICAL_PENDING)) {
            hit.source->ClearCond(UNIT_COND_CRITICAL_PENDING);
            hit.source->SetCond(UNIT_COND_CRITICAL_HIT);
        }
        if (battle && Battle_GetChain(battle) > 0)
            hit.source->SetCond(UNIT_COND_CHAINED);
    }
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
        int kind = 9, cmd = 0, isAilment = 1, extra = 0;
        BattleUnit_TryAddEffect(unit, kind, power, cmd, isAilment, effects.stun.turns[0] + effects.stun.turns[1], extra,
            hit.source->side, true);
    }
    if (effects.effect15.count > 0) {
        int power = effects.effect15.values[0] + effects.effect15.values[1];
        int kind = 8, cmd = 0, isAilment = 0, extra = 0;
        BattleUnit_TryAddEffect(unit, kind, power, cmd, isAilment,
            effects.effect15.turns[0] + effects.effect15.turns[1], extra, hit.source->side, true);
    }
    if (effects.charge.count > 0) {
        if (hit.source) {
            AddCharge(hit.source, effects.charge.turns[0] + effects.charge.turns[1]);
        }
    }
    if (effects.effect17.count > 0) {
        int power = effects.effect17.values[0] + effects.effect17.values[1];
        int kind = 0x16, cmd = 0, isAilment = 1, amount = 2;
        BattleUnit_TryAddEffect(unit, kind, power, cmd, isAilment, amount,
            effects.effect17.turns[0] + effects.effect17.turns[1], hit.source->side, true);
    }
    if (effects.hpDrain.count > 0) {
        int amount = (int)((float)(hit.damage * (effects.hpDrain.turns[0] + effects.hpDrain.turns[1])) / 100.0f);
        Chara_AddHp(hit.source->actor, amount);
        Battle *battle = Battle_Get();
        if (battle)
            BattleHud_ShowRecovery(battle->hud, hit.source->side, amount, -1, 12, 0, 0, 0);
    }
    int mp = 0;
    if (effects.mpDrain.count > 0) {
        int amount = (int)((float)(hit.damage * (effects.mpDrain.turns[0] + effects.mpDrain.turns[1])) / 100.0f);
        Chara_AddMp(hit.source->actor, amount);
        mp = amount;
        Battle *battle = Battle_Get();
        if (battle)
            BattleHud_ShowRecovery(battle->hud, hit.source->side, -1, amount, 12, 0, 0, 0);
    }
    if (effects.effect34.count > 0) {
        int power = effects.effect34.values[0] + effects.effect34.values[1];
        int kind = 0x11, cmd = 0, isAilment = 0, amount = 2;
        BattleUnit_TryAddEffect(unit, kind, power, cmd, isAilment, amount,
            effects.effect34.turns[0] + effects.effect34.turns[1], hit.source->side, true);
    }
    Battle *battle = Battle_Get();
    AddAttackEffect(unit, hit, battle);
    if (HasEffectInAnyGroup(unit->effects, 0x18)) {
        hit.damage = mp = 0;
        if (hit.source)
            hit.source->hitFlags |= HIT_NO_EFFECT;
    }
    int damage = hit.damage;
    if (hit.source) {
        hit.source->damageTotal += damage;
        hit.source->turnDamage += damage;
    }
    BattleUnit_ApplyHpMpLoss(unit, damage, mp);
    MarkHitConditions(unit, hit, battle);
    bool isShielded = HasEffectInAnyGroup(unit->effects, 0x16);
    if (action != -1) {
        if (isShielded) {
            action = 8;
            hit.action = action;
            BattleUnit_PlayHitEffect(unit);
            if (hit.source)
                hit.source->hitFlags |= HIT_SHIELDED;
        } else
            unit->reactFlags |= UNIT_REACT_HIT;
    }
    HitEffectParams params;
    params.sound = hit.sound;
    params.bone = hit.bone;
    params.effect = hit.effect;
    BattleUnit_StartHitEffect(unit, params);
    if (action != -1 && unit->HasReact(UNIT_REACT_GUARD)) {
        params.sound = hit.sound;
        params.bone = 7;
        params.effect = 0x100700A;
        BattleUnit_StartHitEffect(unit, params);
        unit->reactFlags &= ~UNIT_REACT_GUARD;
        if (hit.source)
            hit.source->hitFlags |= HIT_BREAKS_GUARD;
    }
    return action;
}

struct Tab {
    char p[0x5C];
    int r[7];
};

struct Res {
    int dmg, action;
    REF(BattleUnit) src;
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

inline int AttackIdOf(const BattleUnit *self)
{
    return self->actionAtk;
}

inline bool HasAt(EffectGroup *group, int i, int j)
{
    int word, bit;
    Flag_Split(j, &word, &bit);
    return (group[i].flags[word] & (1 << bit)) != 0;
}

inline bool HasEffectAnywhere(EffectGroup *group, int effect)
{
    int count = 0;
    for (int i = 0; i < 7; i++)
        if (HasAt(group, i, effect))
            count++;
    return count > 0;
}

inline int Rate(Tab *table, int k)
{
    if (k == 1)
        return table->r[1];
    if (k == 2)
        return table->r[2];
    if (k == 3)
        return table->r[3];
    if (k == 4)
        return table->r[4];
    if (k == 5)
        return table->r[5];
    if (k == 6)
        return table->r[6];
    return table->r[0];
}

inline int AddPercent(int base, int side, int percent, bool isPlain)
{
    return Param_AddPercent(base, side, percent, isPlain);
}

void BattleUnit_PrepareHit(BattleUnit *unit, int unused, bool flag, int slot, int kind)
{
    PendingEntry entry;
    Res result;
    if (!BattleUnit_FindNextHit(unit, &entry)) {
        (*(Res *)&unit->hitDamage) = result;
        return;
    }
    result.src = unit;
    BattleUnit *foe = unit->GetFoe();
    if (!foe) {
        (*(Res *)&unit->hitDamage) = result;
        return;
    }
    Info info;
    info.power = AtkData_Get00(AttackIdOf(unit));
    info.reduction = flag != 0;
    if (HasEffectAnywhere(foe->effects, 0x18))
        info.crit = true;
    info.critMod = BattleUnit_GetCritMod(unit);
    info.attackMod = BattleUnit_GetAttackMod(unit, slot);
    info.defenseMod = BattleUnit_GetDefenseMod(foe);
    info.damageCut = BattleUnit_GetDamageCut(foe);
    if (unit->GetKind() == 0x6F) {
        int maxHp = Chara_GetMaxHp(unit->actor);
        int lost = maxHp - Chara_GetHp(unit->actor);
        info.multiplier = ((float)info.power + (float)(info.power * lost) / (float)maxHp) / 100.0f;
    }
    Damage_CalcPhysical(unit->actor, foe->actor, (DamageView *)&info);
    bool isCrit = info.isCrit;
    int damage = info.damage;
    int action = 4;
    if (flag)
        action = -1;
    Tab *times = ((Tab *)AS_POINTER(unit->actionTimes));
    if (isCrit) {
        unit->condFlags |= UNIT_COND_CRITICAL_PENDING;
        result.sound = entry.sounds[1];
        result.bone = entry.bones[1];
        result.effect = entry.effects[1];
        unit->hitFlags |= HIT_CRITICAL;
    } else {
        result.sound = entry.sounds[0];
        result.bone = entry.bones[0];
        result.effect = entry.effects[0];
    }
    if (flag)
        unit->hitFlags |= HIT_SHIELDED;
    int rate = Rate(times, kind);
    int bonus = 0;
    if (kind >= 2 && unit->chainRateBonus > 0)
        bonus = unit->chainRateBonus;
    int rateBonus = bonus;
    damage = (int)((float)damage * ((float)(rateBonus + rate) / 100.0f));
    if (unit->ailmentFlags & AILMENT_WEAKENS_ATTACK) {
        int statSide = 1;
        if (unit->side == 0)
            statSide = 0;
        damage = AddPercent(damage, statSide, unit->ailmentValue, false);
    }
    result.dmg = damage;
    result.action = action;
    result.slot = slot;
    result.extra = flag ? 0 : entry.extra;
    (*(Res *)&unit->hitDamage) = result;
}

struct Al {
    Al() {}

    Al(const Al &) {}
};

struct TList : List<UnitPattern> {
    TList(const Al &a = Al())
    {
        Al t;
        Al t2(t);
        head = 0;
        TNode<UnitPattern> *n = (TNode<UnitPattern> *)Mem_New(sizeof(TNode<UnitPattern>));
        n->next = n;
        n->prev = n;
        head = n;
        List_ClearNoFail_0899FE38((ListHead *)this);
    }

    ~TList()
    {
        List_ClearNoFail_0899FE38((ListHead *)this);
        if (head)
            Mem_Free(head);
    }
};

void BattleUnit_PickPattern(UnitPattern *out, BattleUnit *unit, int *cmds, int *supportCmd, int *supportSlot,
    int *supportRate, int *pickedIndex)
{
    bool found = false;
    UnitPattern best;
    *pickedIndex = -1;
    if (unit->patterns.size() == 0) {
        found = false;
    } else {
        TList candidates;
        List<UnitPattern>::iterator it;
        int total = 0;
        UnitPattern last;
        bool hasFallback = false;
        int priority = 0;
        for (it = unit->patterns.begin(); it != unit->patterns.end(); ++it) {
            UnitPattern pattern = *it;
            bool allowed = true;
            if (pattern.weight == 0) {
                last = pattern;
                hasFallback = true;
            } else if (UnitPattern_CheckConds(unit, pattern.cond.a, pattern.cond.b, pattern.cond.c, pattern.cond.d,
                           pattern.cond.e, pattern.cond.f, pattern.cond.g, pattern.cond.h)) {
                for (int i = 0; i < 6; i++)
                    if (!UnitPattern_IsCommandAllowed(pattern.commands[i], unit->side)) {
                        allowed = false;
                        break;
                    }
                if (allowed) {
                    if (priority < pattern.priority)
                        priority = pattern.priority;
                    candidates.push_back(pattern);
                    total += pattern.weight;
                }
            }
        }
        if (candidates.size()) {
            if (priority > 0) {
                for (it = candidates.begin(); it != candidates.end();) {
                    UnitPattern pattern = *it;
                    if (pattern.priority != priority) {
                        total -= pattern.weight;
                        it = candidates.erase(it);
                    } else
                        ++it;
                }
            }
            int passed = 0;
            Rng rng;
            int roll = rng.Next() % total + 1;
            int index = 0;
            for (it = candidates.begin(); it != candidates.end(); ++it) {
                UnitPattern pattern = *it;
                bool hit = roll <= pattern.weight + passed;
                if (hit) {
                    best = pattern;
                    for (int i = 0; i < 6; i++)
                        cmds[i] = UnitPattern_GetPriority(pattern.commands[i]);
                    *supportCmd = pattern.f0;
                    *supportSlot = pattern.f4;
                    *supportRate = pattern.f8;
                    found = true;
                    *pickedIndex = index;
                    break;
                }
                passed += pattern.weight;
                index++;
            }
        } else if (hasFallback) {
            found = true;
            for (int i = 0; i < 6; i++)
                cmds[i] = UnitPattern_GetPriority(last.commands[i]);
            best = last;
        }
    }
    if (!found)
        for (int i = 0; i < 6; i++)
            cmds[i] = 0;
    *out = best;
}

int BattleUnit_TakeHit(BattleUnit *unit)
{
    if (unit->pendingEntries.size()) {
        Battle *battle = Battle_Get();
        List<PendingEntry>::iterator it;
        it = unit->pendingEntries.begin();
        while (it != unit->pendingEntries.end()) {
            if ((*it).frame == unit->frame) {
                if (battle) {
                    it = unit->pendingEntries.erase(it);
                }
                return 1;
            }
            it++;
        }
    }
    return 0;
}

int BattleUnit_FindNextHit(BattleUnit *unit, PendingEntry *best)
{
    int found = 0;
    if (!unit->pendingEntries.size()) {
        return 0;
    }
    List<PendingEntry>::iterator it;
    it = unit->pendingEntries.begin();
    while (it != unit->pendingEntries.end()) {
        if (best->frame == -1 || (*it).frame < best->frame) {
            *best = *it;
            found = 1;
        }
        ++it;
    }
    return found;
}

int BattleUnit_TakeSkillHit(BattleUnit *unit)
{
    if (unit->messages.size()) {
        List<UnitMessage>::iterator it, old;
        it = unit->messages.begin();
        while (it != unit->messages.end()) {
            if ((*it).frame == unit->frame) {
                *(UnitMessage *)&unit->skillHitFrame = UnitMessage(*it);
                it = unit->messages.erase(it);
                return 1;
            } else if ((*it).frame < unit->frame)
                it = unit->messages.erase(it);
            else {
                old.node = it.node;
                ++it;
            }
        }
    }
    return 0;
}
