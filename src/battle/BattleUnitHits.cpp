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

inline bool Bt(const int (*f)[3], int i, int n)
{
    int w, k;
    Flag_Split(n, &w, &k);
    return (f[i][w] & (1 << k)) != 0;
}

inline bool Any(Unit *unit, int f)
{
    int n = 0;
    for (int i = 0; i < 7; i++)
        if (Bt(unit->effects.v, i, f))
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

inline void SetCrit(SkillParams *skillParams, const Unit *unit)
{
    skillParams->reduction = unit->state == 8 ? 2 : 0;
}

FORCE_INLINE void SetSkillPower(BattleUnit *unit, BattleUnit *target, SkillParams &a, int kind)
{
    if (kind == 0xF || kind == 0x20) {
        int p = SkillData_Get10(a.id);
        int q = Chara_GetMagic((Actor *)(((Unit *)unit)->actor));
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
        int mx = Chara_GetMaxHp((Actor *)(((Unit *)unit)->actor));
        int hp = Chara_GetHp((Actor *)(((Unit *)unit)->actor));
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
}

static inline void AddSkillEffect(
    BattleUnit *unit, BattleUnit *target, const HitEffectParams &r, const SkillParams &a, const int &kind)
{
    if (r.addsEffect) {
        int c1 = SkillData_Get12(a.id), c2 = SkillData_Get14(a.id), c3 = SkillData_Get1E(a.id),
            c4 = SkillData_Get20(a.id), c5 = SkillData_Get22(a.id);
        BattleUnit_TryAddEffect(target, c1, c2, c3, c4, c5, SkillData_Get24(a.id), ((Unit *)unit)->side, true);
        if (kind == 0xB && a.id != 0x24) {
            int side = 0;
            if (((Unit *)target)->side == 0 || ((Unit *)target)->side == 2)
                side = 1;
            Battle *b = Battle_Get();
            if (b)
                BattleHud_ShowDamage(b->hud, side, -1, 0xC, 0, 0, ((Unit *)unit)->hitFlags);
        }
        if (a.id == 0x24)
            ((Unit *)unit)->foe->hitFlags |= HIT_NO_EFFECT;
    }
}

FORCE_INLINE void MarkSkillHit(
    BattleUnit *unit, BattleUnit *target, HitEffectParams &r, const SkillParams &a, const bool &ok)
{
    if (a.crit)
        ((Unit *)unit)->Mark(HIT_CRITICAL);
    if (a.id == 0x199 && Has(((Unit *)target)->ailmentFlags, AILMENT_POISON)) {
        ((Unit *)target)->GrowStack();
    }
    if (ok && Any((Unit *)target, 0x16)) {
        int v = Skill_GetMpCost(a.id, (Actor *)(((Unit *)unit)->actor), 1);
        Chara_AddMp((Actor *)(((Unit *)target)->actor), v);
        Battle *b = Battle_Get();
        if (b)
            BattleHud_ShowRecovery(b->hud, ((Unit *)target)->side, -1, v, 0xC, 0, 0, 0);
        r.action = 8;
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
        int x = ((Unit *)unit)->actor, y = ((Unit *)target)->actor;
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
                BattleHud_ShowRecovery(b->hud, ((Unit *)unit)->side, h, -1, 0xC, 0, 0, 0);
        }
        if (kind == 0x26) {
            if (BattleUnit_StealBuffs(target, (Unit *)unit))
                ((Unit *)unit)->Mark(0x4000);
        } else if (kind == 0x27)
            k24 = 2;
        if (BattleUnit_ApplyCure(target, kind, k24)) {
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
        AddSkillEffect(unit, target, r, a, kind);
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
            BattleUnit_ReactToHit(target);
            ((Unit *)unit)->Mark(HIT_SHIELDED);
        } else if (b1) {
            HitEffectParams q;
            q.sound = -1;
            q.bone = 7;
            q.effect = 0x100700A;
            BattleUnit_StartHitEffect(target, q);
            ((Unit *)target)->reactFlags &= ~UNIT_REACT_GUARD;
            ((Unit *)unit)->Mark(HIT_BREAKS_GUARD);
        }
        MarkSkillHit(unit, target, r, a, ok);
    } else if (a.reduction)
        r.action = -1;
    if (Any((Unit *)target, 0x18) && !b2)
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

int BattleUnit_GetAtkForAction(BattleUnit *battle, int action)
{
    int result = -1;
    int script = result;
    switch (action) {
    case 9:
        script = 5;
        break;
    case 10:
        script = 6;
        break;
    case 11:
        script = 7;
        break;
    case 12:
        script = 0;
        break;
    case 13:
        script = 1;
        break;
    case 14:
        script = 2;
        break;
    case 15:
        script = 8;
        break;
    case 16:
        script = 9;
        break;
    case 17:
        script = 10;
        break;
    case 18:
        script = 3;
        break;
    case 19:
        script = 4;
        break;
    }
    if (script != -1) {
        result = BattleUnit_GetAtkId((BattleUnit *)((BattleScript *)battle), script);
    }
    return result;
}

typedef struct Record {
    void *model, *resource;
} Record;

typedef struct Holder {
    char pad[8];
    Record *record;
} Holder;

typedef struct RelocateModelsUnit {
    char pad[0x3F0];
    int state;
    char gap[0x4E8];
    Holder *holder;
} RelocateModelsUnit;

void BattleUnit_RelocateModels(BattleUnit *unit)
{
    if (unit->actor) {
        Model_Relocate((Model *)(&((RelocateModelsUnit *)unit->actor)->state));
        if (((RelocateModelsUnit *)unit->actor)->holder->record->resource)
            MotionPak_Relocate((MotionPak *)(((RelocateModelsUnit *)unit->actor)->holder->record->resource));
    }
    if (unit->camBank)
        CamBank_Relocate((CamBank *)unit->camBank);
    if (unit->prop) {
        Model_Relocate((Model *)(*(void **)((Record *)unit->prop)->model));
        if (unit->kind == CHARA_KIARA)
            UvAnimData_Relocate((UvAnimData *)((char *)((Record *)unit->prop)->model + 0x24));
        Record *record = (Record *)unit->prop;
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
        a = (short *)unit->actor->skillTable;
        break;
    case 2:
        b = (short *)unit->actor->skillTable;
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

int BattleUnit_Mp(int index)
{
    Battle *battle = Battle_Get();
    if (!battle) {
        return 0;
    }
    BattleUnit *unit = Battle_UnitAt(battle->units, index);
    if (!unit) {
        return 0;
    }
    int character = (int)unit->actor;
    int extra = Battle_GetCmdMpCost(battle, index, battle->actionIdx);
    int base = Chara_GetMp((Actor *)character);
    BattleSide *sides = battle->side;
    return extra + (base - sides[index].mpUsed);
}

float BattleUnit_MpPercent(int index)
{
    Battle *battle = Battle_Get();
    if (battle) {
        BattleUnit *unit = Battle_UnitAt(battle->units, index);
        if (unit) {
            int id = (int)unit->actor;
            int hp = BattleUnit_Mp(index);
            if (hp <= 0 || Chara_GetMaxMp((Actor *)id) <= 0)
                return 0.0f;
            return (float)hp / (float)Chara_GetMaxMp((Actor *)id) * 100.0f;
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

inline bool HasA(const Flags *flags, int n, int k)
{
    int q, r;
    Flag_Split(k, &q, &r);
    return (flags[n].w[q] & (1 << r)) != 0;
}

inline bool Has(const Flags *flags, int k)
{
    int q, r;
    Flag_Split(k, &q, &r);
    return (flags->w[q] & (1 << r)) != 0;
}

inline bool Get(const Flags *flags, int q, int r)
{
    return (flags->w[q] & (1 << r)) != 0;
}

inline const Flags *At(const Flags *flags, int n)
{
    return flags + n;
}

inline bool K1(const BattleUnit *unit, int n, int k)
{
    int q, r;
    Flag_Split(k, &q, &r);
    return Get(&((Flags *)unit->effects)[n], q, r);
}

inline int CntA(const BattleUnit *self)
{
    int c = 0;
    for (int i = 0; i < 35; i++) {
        for (int k = 0; k < 7; k++) {
            if (K1(self, k, i)) {
                c++;
                break;
            }
        }
    }
    return c;
}

bool BattleUnit_CheckPatternCond(BattleUnit *unit, int type, int kind)
{
    Battle *battle = (Battle_Get());
    if (battle == 0)
        return 0;
    bool r = false;
    Actor *o0 = unit->master ? unit->master->actor : 0;
    BattleUnit *foe = unit->foe;
    Actor *actor = o0;
    Actor *ta = foe ? foe->actor : 0;
    switch (type) {
    case 0x0:
        r = true;
        break;
    case 0x1:
        r = Chara_GetHpPercent(unit->actor) <= 25.0f;
        break;
    case 0x2:
        r = Chara_GetHpPercent(unit->actor) <= 50.0f;
        break;
    case 0x3:
        r = Chara_GetHpPercent(unit->actor) >= 51.0f;
        break;
    case 0x4:
        r = Chara_GetMpPercent(unit->actor) == 100.0f;
        break;
    case 0x5:
        r = Chara_GetMpPercent(unit->actor) >= 75.0f;
        break;
    case 0x6:
        r = Chara_GetMpPercent(unit->actor) >= 50.0f;
        break;
    case 0x7:
        r = Chara_GetMpPercent(unit->actor) >= 25.0f;
        break;
    case 0x8:
        r = actor && Chara_GetMpPercent(actor) == 100.0f;
        break;
    case 0x9:
        r = actor && Chara_GetMpPercent(actor) >= 75.0f;
        break;
    case 0xa:
        r = actor && Chara_GetMpPercent(actor) >= 50.0f;
        break;
    case 0xb:
        r = actor && Chara_GetMpPercent(actor) >= 25.0f;
        break;
    case 0xc:
        r = unit->ailmentFlags != 0;
        break;
    case 0xd:
        r = foe->ailmentFlags != 0;
        break;
    case 0xe:
        r = battle->actionCount >= 0x48;
        break;
    case 0xf:
        r = battle->actionCount >= 0x24;
        break;
    case 0x10:
        r = battle->actionCount >= 0x12;
        break;
    case 0x11:
        r = battle->actionCount < 0x12;
        break;
    case 0x19:
        r = !battle->HasFlags(8);
        break;
    case 0x1a:
        r = battle->HasFlags(8);
        break;
    case 0x1b:
        r = battle->turn + 1 == kind;
        break;
    case 0x1c:
        r = (battle->turn + 1) % kind == 0;
        break;
    case 0x1d:
        r = (battle->turn + 1) % kind == 1;
        break;
    case 0x1e:
        r = (battle->turn + 1) % kind == 2;
        break;
    case 0x1f:
        r = (battle->turn + 1) % kind == 3;
        break;
    case 0x20:
        r = (battle->turn + 1) % kind == 4;
        break;
    case 0x21:
        r = (battle->turn + 1) % kind == 5;
        break;
    case 0x34:
        r = (battle->turn + 1) % kind == 6;
        break;
    case 0x35:
        r = (battle->turn + 1) % kind == 7;
        break;
    case 0x36:
        r = (battle->turn + 1) % kind == 8;
        break;
    case 0x37:
        r = (battle->turn + 1) % kind == 9;
        break;
    case 0x22:
        r = battle->turn + 1 >= kind;
        break;
    case 0x23:
        r = Chara_GetHpPercent(unit->actor) <= (float)kind;
        break;
    case 0x24:
        r = Chara_GetHpPercent(unit->actor) > (float)kind;
        break;
    case 0x25:
        if (kind >= 0 && kind < 7) {
            int c = 0;
            for (int i = 0; i < 35; i++) {
                if (HasA(((Flags *)unit->effects), kind, i))
                    c++;
            }
            r = c > 0;
        }
        break;
    case 0x26:
        if (kind >= 0 && kind < 7) {
            int c = 0;
            for (int i = 0; i < 35; i++) {
                if (HasA(((Flags *)unit->effects), kind, i))
                    c++;
            }
            r = c < 1;
        }
        break;
    case 0x27:
        r = BattleUnit_HasEffectOp(unit, kind);
        break;
    case 0x28:
        r = !BattleUnit_HasEffectOp(unit, kind);
        break;
    case 0x29: {
        int id = UnitPattern_GetPriority(kind);
        for (int i = 0; i < 6; i++) {
            if (battle->Side(unit->side).lastCmds[i] == id && battle->Side(unit->side).prevSkillUsed[i]) {
                r = true;
                break;
            }
        }
    } break;
    case 0x2a: {
        r = true;
        int id = UnitPattern_GetPriority(kind);
        for (int i = 0; i < 6; i++) {
            if (battle->Side(unit->side).lastCmds[i] == id && battle->Side(unit->side).prevSkillUsed[i]) {
                r = false;
                break;
            }
        }
    } break;
    case 0x2b:
        r = unit->houguUses == 0;
        break;
    case 0x2c:
        r = Chara_GetHpPercent(ta) <= (float)kind;
        break;
    case 0x2d:
        r = Chara_GetHpPercent(ta) > (float)kind;
        break;
    case 0x2e: {
        int c = CntA(foe);
        r = c >= kind;
    } break;
    case 0x2f:
        r = BattleUnit_HasEffectOp(foe, kind);
        break;
    case 0x30:
        switch (kind) {
        case 1:
            r = BattleUnit_HasEffectOp(foe, 5);
            break;
        case 2:
            r = BattleUnit_HasEffectOp(foe, 6);
            break;
        case 3:
            r = BattleUnit_HasEffectOp(foe, 7);
            break;
        case 4:
            r = BattleUnit_HasEffectOp(foe, 8);
            break;
        }
        break;
    case 0x31:
        switch (kind) {
        case 1:
            r = !BattleUnit_HasEffectOp(foe, 5);
            break;
        case 2:
            r = !BattleUnit_HasEffectOp(foe, 6);
            break;
        case 3:
            r = !BattleUnit_HasEffectOp(foe, 7);
            break;
        case 4:
            r = !BattleUnit_HasEffectOp(foe, 8);
            break;
        }
        break;
    case 0x3b:
    case 0x3c:
    case 0x3d: {
        unsigned int c = 0;
        if (BattleUnit_HasEffectOp(foe, 5))
            c = 1;
        if (BattleUnit_HasEffectOp(foe, 6))
            c++;
        if (BattleUnit_HasEffectOp(foe, 7))
            c++;
        if (BattleUnit_HasEffectOp(foe, 8))
            c++;
        if (type == 0x3b)
            r = (int)c >= kind;
        else if (type == 0x3c)
            r = (int)c <= kind;
        else if (type == 0x3d)
            r = kind == c;
        break;
    }
    case 0x32:
        for (int i = 0; i < 6; i++) {
            if (battle->Side(foe->side).lastCmds[i] == 0x20) {
                r = true;
                break;
            }
        }
        break;
    case 0x33:
        r = BattleUnit_HasEffectOp(foe, 5) && BattleUnit_HasEffectOp(foe, 6) && BattleUnit_HasEffectOp(foe, 7) &&
            BattleUnit_HasEffectOp(foe, 8);
        break;
    case 0x38:
        r = unit->houguUses >= kind;
        break;
    case 0x39:
        r = unit->houguUses <= kind;
        break;
    case 0x3a:
        r = unit->houguUses == kind;
        break;
    case 0x3e:
        r = unit->chargeLevel <= kind;
        break;
    case 0x3f:
        r = unit->chargeLevel > kind;
        break;
    default:
        r = false;
        break;
    }
    return r;
}

void BattleUnit_ApplyHpMpLoss(BattleUnit *unit, int hp, int mp)
{
    if (HasEffect((Effects *)unit->effects, 24)) {
        hp = 0;
        mp = 0;
    }
    Chara_AddHp(unit->actor, (int)(0u - hp));
    Chara_AddMp(unit->actor, (int)(0u - mp));
}

static inline int SumForSlot(BattleUnit *actor, int slotId, int kind)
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
    group.count = BattleUnit_GetEffects(actor, group.values, group.sources, slotId, kind);
    int index = 0;
    if (index < group.count) {
        do {
            sum += group.values[index];
            ++index;
        } while (index < group.count);
    }
    return (int)sum;
}

float BattleUnit_GetAttackMod(BattleUnit *actor, int slot)
{
    BattleUnit *owner = actor;
    unsigned int flat = SumForSlot(owner, slot, 0);
    unsigned int bonus = SumForSlot(owner, slot, 1);
    unsigned int extra = SumForSlot(owner, slot, 9);
    unsigned int reduction = SumForSlot(owner, slot, 5);
    int skill25 = SumForSlot(owner, -1, 25);
    int bonus28 = SumForSlot(owner, -1, 28);
    int penalty = 0;
    if ((unsigned char)((owner->ailmentFlags & 0x20) != 0))
        penalty = owner->ailmentValue;
    int bonus32 = SumForSlot(owner, -1, 32);
    if (bonus32 <= 0)
        bonus32 = (0u - (bonus28 + skill25));
    unsigned int value = (bonus + flat);
    return (int)(value + extra - reduction + bonus32) + penalty * -0.125f;
}

float BattleUnit_GetDefenseMod(BattleUnit *actor)
{
    unsigned int base = SumContributions(actor, 2);
    unsigned int reduction = SumContributions(actor, 6);
    int extra25 = SumContributions(actor, 25);
    int extra28 = SumContributions(actor, 28);
    unsigned int extra32 = SumContributions(actor, 32);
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

int BattleUnit_CanUseSkill(BattleUnit *state, int skill, int slot)
{
    Battle *battle = Battle_Get();
    if (!battle)
        return 0;
    int allowed = 0;
    int phase = BattleEffect_GetFieldSlot();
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
        if (phase == 1)
            allowed = 1;
        break;
    case 4:
        if (state->chargeLevel >= 2)
            allowed = 1;
        break;
    case 5:
        if (state->chargeLevel >= 1)
            allowed = 1;
        break;
    case 6:
        if (state->chargeLevel >= 3)
            allowed = 1;
        break;
    case 7:
        if (state->chargeLevel >= 5)
            allowed = 1;
        break;
    case 8:
        if (Chara_GetHpPercent(state->actor) <= 30.0f)
            allowed = 1;
        break;
    case 9:
        if (slot >= 0) {
            BattleSide *sides = battle->side;
            unsigned char *flags = (unsigned char *)sides[state->side].skillUsed;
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
        if (state->side == 0) {
            if (phase == 1)
                allowed = 1;
        } else if (state->side == 1 && phase == 2) {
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

inline BattleUnit *At(BattleUnit **u, int i)
{
    if (i < 0 || i >= 4)
        return 0;
    return u[i];
}

inline BattleUnit *V(BattleUnit **u, int i)
{
    if (i < 0 || i >= 4)
        return 0;
    return *u;
}

void BattleUnit_GetTargets(BattleUnit *unit, int kind, BattleUnit **out)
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
            int n = 0;
            BattleUnit **p = out;
            out = battle->units;
            for (; i < 4; i++, out++) {
                BattleUnit *candidate = V(out, i);
                if (candidate && i != unit->side) {
                    p[n] = candidate;
                    n++;
                }
            }
        }
        break;
    }
    case 4: {
        Battle *battle = Battle_Get();
        if (battle) {
            int i = 0;
            int n = 0;
            BattleUnit **p = out;
            out = battle->units;
            for (; i < 4; i++, out++) {
                BattleUnit *target = V(out, i);
                if (target && target->role == 2) {
                    p[n] = target;
                    n++;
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
    int r0 = Chara_GetScaledMaxHp((Actor *)(*(int *)&unit->actor), 0);
    Chara_SetMaxHp((Actor *)(*(int *)&unit->actor), r0);
    Chara_FillHp((Actor *)(*(int *)&unit->actor), 0, 0);
}

typedef struct S1 S1;

struct S1 {
    int actor;
};

void BattleUnit_InitMp(BattleUnit *battleUnit)
{
    S1 *p0 = (S1 *)battleUnit;
    volatile int new_var;
    int new_var2;
    int result;
    result = (new_var = p0->actor);
    new_var2 = 0x0;
    Chara_RecalcMaxMp((Actor *)result, new_var2);
}

unsigned int BattleUnit_ApplyCure(BattleUnit *unit, unsigned int param_2, unsigned int mode)
{
    unsigned int uVar1;
    int iVar2;

    iVar2 = 0;
    uVar1 = 0;
    switch (param_2) {
    case 6:
        iVar2 = BattleUnit_CureAilments(unit, 0);
        break;
    case 7:
    case 8:
        iVar2 = BattleUnit_CureAilments(unit, 1);
        break;
    case 9:
    case 0x27:
        uVar1 = BattleUnit_RemoveBuffs(unit, mode);
        break;
    case 10:
        iVar2 = BattleUnit_CureAilments(unit, 2);
    }
    if (iVar2 != 0) {
        unit->hitFlags = unit->hitFlags | HIT_CURES;
    }
    return uVar1;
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

static inline void AddAttackEffect(BattleUnit *unit, const UnitHit &hit, Battle *b)
{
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
}

static inline void MarkHitConditions(BattleUnit *unit, const UnitHit &hit, Battle *b)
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
        if (b && Battle_GetChain(b) > 0)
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
    AddAttackEffect(unit, hit, b);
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
    MarkHitConditions(unit, hit, b);
    bool any = HasEffectInAnyGroup(unit->effects, 0x16);
    if (action != -1) {
        if (any) {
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
    BattleUnit *src;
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

inline int F1124(const BattleUnit *self)
{
    return self->actionAtk;
}

inline bool HasAt(EffectGroup *group, int i, int j)
{
    int word, bit;
    Flag_Split(j, &word, &bit);
    return (group[i].flags[word] & (1 << bit)) != 0;
}

inline bool AnyAt(EffectGroup *group, int j)
{
    int n = 0;
    for (int i = 0; i < 7; i++)
        if (HasAt(group, i, j))
            n++;
    return n > 0;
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

inline int Scale(int a, int b, int c, bool d)
{
    return Param_AddPercent(a, b, c, d);
}

void BattleUnit_PrepareHit(BattleUnit *unit, int unused, bool flag, int slot, int kind)
{
    PendingEntry e;
    Res r;
    if (!BattleUnit_FindNextHit(unit, &e)) {
        (*(Res *)&unit->hitDamage) = r;
        return;
    }
    r.src = unit;
    BattleUnit *foe = unit->GetFoe();
    if (!foe) {
        (*(Res *)&unit->hitDamage) = r;
        return;
    }
    Info info;
    info.power = AtkData_Get00(F1124(unit));
    info.reduction = flag != 0;
    if (AnyAt((foe->effects), 0x18))
        info.crit = true;
    info.critMod = BattleUnit_GetCritMod(unit);
    info.attackMod = BattleUnit_GetAttackMod(unit, slot);
    info.defenseMod = BattleUnit_GetDefenseMod(foe);
    info.damageCut = BattleUnit_GetDamageCut(foe);
    if (unit->GetKind() == 0x6F) {
        int m = Chara_GetMaxHp(unit->actor);
        int lost = m - Chara_GetHp(unit->actor);
        info.multiplier = ((float)info.power + (float)(info.power * lost) / (float)m) / 100.0f;
    }
    Damage_CalcPhysical(unit->actor, foe->actor, (DamageView *)&info);
    bool hit = info.isCrit;
    int dmg = info.damage;
    int f4 = 4;
    if (flag)
        f4 = -1;
    Tab *TValue = ((Tab *)unit->actionTimes);
    if (hit) {
        unit->condFlags |= UNIT_COND_CRITICAL_PENDING;
        r.sound = e.first[1];
        r.bone = e.second[1];
        r.effect = e.third[1];
        unit->hitFlags |= HIT_CRITICAL;
    } else {
        r.sound = e.first[0];
        r.bone = e.second[0];
        r.effect = e.third[0];
    }
    if (flag)
        unit->hitFlags |= HIT_SHIELDED;
    int rate = Rate(TValue, kind);
    int add = 0;
    if (kind >= 2 && unit->chainRateBonus > 0)
        add = unit->chainRateBonus;
    int z = add;
    dmg = (int)((float)dmg * ((float)(z + rate) / 100.0f));
    if (unit->ailmentFlags & AILMENT_WEAKENS_ATTACK) {
        int who = 1;
        if (unit->side == 0)
            who = 0;
        dmg = Scale(dmg, who, unit->ailmentValue, false);
    }
    r.dmg = dmg;
    r.action = f4;
    r.slot = slot;
    r.extra = flag ? 0 : e.extra;
    (*(Res *)&unit->hitDamage) = r;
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

void BattleUnit_PickPattern(UnitPattern *ret, BattleUnit *unit, int *out, int *o1, int *o2, int *o3, int *o4)
{
    bool found = false;
    UnitPattern best;
    *o4 = -1;
    if (unit->patterns.size() == 0) {
        found = false;
    } else {
        TList tmp;
        List<UnitPattern>::iterator it;
        int total = 0;
        UnitPattern last;
        bool any = false;
        int prio = 0;
        for (it = unit->patterns.begin(); it != unit->patterns.end(); ++it) {
            UnitPattern e = *it;
            bool ok = true;
            if (e.weight == 0) {
                last = e;
                any = true;
            } else if (UnitPattern_CheckConds(
                           unit, e.cond.a, e.cond.b, e.cond.c, e.cond.d, e.cond.e, e.cond.f, e.cond.g, e.cond.h)) {
                for (int i = 0; i < 6; i++)
                    if (!UnitPattern_IsCommandAllowed(e.commands[i], unit->side)) {
                        ok = false;
                        break;
                    }
                if (ok) {
                    if (prio < e.priority)
                        prio = e.priority;
                    tmp.push_back(e);
                    total += e.weight;
                }
            }
        }
        if (tmp.size()) {
            if (prio > 0) {
                for (it = tmp.begin(); it != tmp.end();) {
                    UnitPattern e = *it;
                    if (e.priority != prio) {
                        total -= e.weight;
                        it = tmp.erase(it);
                    } else
                        ++it;
                }
            }
            int acc = 0;
            Rng g;
            int r = g.Next() % total + 1;
            int n = 0;
            for (it = tmp.begin(); it != tmp.end(); ++it) {
                UnitPattern e = *it;
                bool hit = r <= e.weight + acc;
                if (hit) {
                    best = e;
                    for (int i = 0; i < 6; i++)
                        out[i] = UnitPattern_GetPriority(e.commands[i]);
                    *o1 = e.f0;
                    *o2 = e.f4;
                    *o3 = e.f8;
                    found = true;
                    *o4 = n;
                    break;
                }
                acc += e.weight;
                n++;
            }
        } else if (any) {
            found = true;
            for (int i = 0; i < 6; i++)
                out[i] = UnitPattern_GetPriority(last.commands[i]);
            best = last;
        }
    }
    if (!found)
        for (int i = 0; i < 6; i++)
            out[i] = 0;
    *ret = best;
}

int BattleUnit_TakeHit(BattleUnit *owner)
{
    if (owner->pendingEntries.size()) {
        Battle *battle = Battle_Get();
        List<PendingEntry>::iterator it;
        it = owner->pendingEntries.begin();
        while (it != owner->pendingEntries.end()) {
            if ((*it).id == owner->frame) {
                if (battle) {
                    it = owner->pendingEntries.erase(it);
                }
                return 1;
            }
            it++;
        }
    }
    return 0;
}

int BattleUnit_FindNextHit(BattleUnit *owner, PendingEntry *best)
{
    int found = 0;
    if (!owner->pendingEntries.size()) {
        return 0;
    }
    List<PendingEntry>::iterator it;
    it = owner->pendingEntries.begin();
    while (it != owner->pendingEntries.end()) {
        if (best->id == -1 || (*it).id < best->id) {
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
