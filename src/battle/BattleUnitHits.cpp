#include "game/actor.h"
#include "game/actor_contributions.h"
#include "game/battle.h"
#include "game/battle_effect_funcs.h"
#include "game/battle_funcs.h"
#include "game/battle_skills.h"
#include "game/battle_unit.h"
#include "game/battle_unit_funcs.h"
#include "game/cam_bank_funcs.h"
#include "game/chara_funcs.h"
#include "game/chara_ids.h"
#include "game/flag_funcs.h"
#include "game/list_funcs.h"
#include "game/model_funcs.h"
#include "game/motion_pak_funcs.h"
#include "game/skill_data_funcs.h"
#include "game/unit_pattern_funcs.h"
#include "game/uv_anim_data_funcs.h"

void BattleUnit_ClearHits(BattleUnit *unit)
{
    List_ClearNoFail_0899EFF8((ListHead *)&unit->pendingEntries);
    List_ClearNoFail_0899FA78((ListHead *)&unit->messages);
}

int BattleUnit_HasAtk(BattleUnit *battleUnit, int arg1)
{
    int var_s0;

    var_s0 = 0;
    if (BattleUnit_GetAtkId(battleUnit, arg1) != -1) {
        var_s0 = 1;
    }
    return var_s0;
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

typedef struct Unit {
    char pad[0x3F0];
    int state;
    char gap[0x4E8];
    Holder *holder;
} Unit;

void BattleUnit_RelocateModels(BattleUnit *unit)
{
    if (unit->actor) {
        Model_Relocate((Model *)(&((Unit *)unit->actor)->state));
        if (((Unit *)unit->actor)->holder->record->resource)
            MotionPak_Relocate((MotionPak *)(((Unit *)unit->actor)->holder->record->resource));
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

struct BattleUnitView : BattleUnit {
    const Flags *Fl(int i) const
    {
        const Flags *p = ((Flags *)effects);
        return &p[i];
    }

    bool HasF(int n, int k) const;
    bool AnyF(int k) const;
    int CntA() const;
    int CntB() const;
    int CntC() const;
    void Add(int i, int &c) const;
    bool AnyG(int k) const;
};

struct BattleSideView : BattleSide {
    int Id(int i) const
    {
        const int *p = lastCmds;
        return p[i];
    }

    unsigned char On(unsigned int i) const { return prevSkillUsed[i]; }
};

struct BattleView : Battle {
    const BattleSideView &At(int i) const
    {
        const BattleSideView *p = ((BattleSideView *)side);
        return p[i];
    }

    bool Is(int m) const { return (flags & m) != 0; }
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

inline bool BattleUnitView::HasF(int n, int k) const
{
    const Flags *flags = ((Flags *)effects);
    int q, r;
    Flag_Split(k, &q, &r);
    return (flags[n].w[q] & (1 << r)) != 0;
}

inline bool BattleUnitView::AnyF(int i) const
{
    for (int k = 0; k < 7; k++) {
        if (Has(&((Flags *)effects)[k], i))
            return true;
    }
    return false;
}

inline bool BattleUnitView::AnyG(int i) const
{
    const Flags *flags = ((Flags *)effects);
    for (int k = 0; k < 7; k++) {
        if (Has(flags + k, i))
            return true;
    }
    return false;
}

inline bool Get(const Flags *flags, int q, int r)
{
    return (flags->w[q] & (1 << r)) != 0;
}

inline const Flags *At(const Flags *flags, int n)
{
    return flags + n;
}

inline bool K1(const BattleUnitView *unit, int n, int k)
{
    int q, r;
    Flag_Split(k, &q, &r);
    return Get(&((Flags *)unit->effects)[n], q, r);
}

inline int BattleUnitView::CntA() const
{
    int c = 0;
    for (int i = 0; i < 35; i++) {
        for (int k = 0; k < 7; k++) {
            if (K1(this, k, i)) {
                c++;
                break;
            }
        }
    }
    return c;
}

inline int BattleUnitView::CntB() const
{
    int c = 0;
    for (int i = 0; i < 35; i++) {
        const Flags *flags = ((Flags *)effects);
        for (int k = 0; k < 7; k++, flags++) {
            if (Has(flags, i)) {
                c++;
                break;
            }
        }
    }
    return c;
}

inline int BattleUnitView::CntC() const
{
    const Flags *flags = ((Flags *)effects);
    int c = 0;
    for (int i = 0; i < 35; i++) {
        for (int k = 0; k < 7; k++) {
            if (Has(&flags[k], i)) {
                c++;
                break;
            }
        }
    }
    return c;
}

inline void BattleUnitView::Add(int i, int &c) const
{
    for (int k = 0; k < 7; k++) {
        if (Has(&((Flags *)effects)[k], i)) {
            c++;
            break;
        }
    }
}

bool BattleUnit_CheckPatternCond(BattleUnitView *unit, int type, int kind)
{
    BattleView *battle = ((BattleView *)Battle_Get());
    if (battle == 0)
        return 0;
    bool r = false;
    Actor *o0 = unit->master ? unit->master->actor : 0;
    BattleUnitView *foe = (BattleUnitView *)unit->foe;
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
        r = !battle->Is(8);
        break;
    case 0x1a:
        r = battle->Is(8);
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
            if (battle->At(unit->side).Id(i) == id && battle->At(unit->side).On(i)) {
                r = true;
                break;
            }
        }
    } break;
    case 0x2a: {
        r = true;
        int id = UnitPattern_GetPriority(kind);
        for (int i = 0; i < 6; i++) {
            if (battle->At(unit->side).Id(i) == id && battle->At(unit->side).On(i)) {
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
        int c = foe->CntA();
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
            if (battle->At(foe->side).Id(i) == 0x20) {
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

float BattleUnit_GetCritMod(Actor *actorArg)
{
    GetCritModActor *actor = (GetCritModActor *)actorArg;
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

int BattleUnit_GetDamageCut(Actor *actorArg)
{
    GetDamageCutActor *actor = (GetDamageCutActor *)actorArg;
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

struct CheckCondBattleUnitView : BattleUnit {
    bool has(unsigned int m) { return (condFlags & m) != 0; }
};

int BattleUnit_CheckCond(BattleUnit *battleUnit, int k)
{
    CheckCondBattleUnitView *unit = (CheckCondBattleUnitView *)battleUnit;
    int r = 0;
    if (k == 0) {
        r = 1;
    } else if (k == 1 && (unit->condFlags & 1)) {
        r = 1;
    } else if (k == 2 && unit->has(2)) {
        r = 1;
    } else if (k == 3 && unit->has(4)) {
        r = 1;
    } else if (k == 5 && unit->has(0x10)) {
        r = 1;
    } else if (k == 7 && unit->has(0x40)) {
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
                BattleUnit *u = V(out, i);
                if (u && i != unit->side) {
                    p[n] = u;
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
        iVar2 = BattleUnit_CureAilments((BattleUnitView *)unit, 0);
        break;
    case 7:
    case 8:
        iVar2 = BattleUnit_CureAilments((BattleUnitView *)unit, 1);
        break;
    case 9:
    case 0x27:
        uVar1 = BattleUnit_RemoveBuffs((BattleUnitView *)unit, mode);
        break;
    case 10:
        iVar2 = BattleUnit_CureAilments((BattleUnitView *)unit, 2);
    }
    if (iVar2 != 0) {
        unit->hitFlags = unit->hitFlags | 0x2000;
    }
    return uVar1;
}

float BattleUnit_GetHpPercent(const float &hp, const float &maxHp)
{
    if (hp < maxHp)
        return (hp / maxHp) * 100.0f;
    return 100.0f;
}
