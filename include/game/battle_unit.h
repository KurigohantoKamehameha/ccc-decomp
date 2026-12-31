#ifndef GAME_BATTLE_UNIT_H
#define GAME_BATTLE_UNIT_H

#include "game/ref.h"
#include "game/bool.h"
#include "game/action.h"
#include "game/flag_funcs.h"
#include "game/vec.h"

#ifdef __cplusplus
#include "game/unit_events.h"
#endif

#ifndef UNIT_LIST
#define UNIT_LIST(type, name) int name
#endif

enum UnitCond {
    UNIT_COND_HIT = 0x1,
    UNIT_COND_CRITICAL_HIT = 0x2,
    UNIT_COND_CHAINED = 0x4,
    UNIT_COND_ACTION_LANDS = 0x10,
    UNIT_COND_CRITICAL_PENDING = 0x40,
    UNIT_COND_FOE_GUARDS = 0x80
};

enum HitFlag {
    HIT_SHIELDED = 0x1,
    HIT_BREAKS_GUARD = 0x2,
    HIT_CRITICAL = 0x4,
    HIT_ADDS_AILMENT = 0x20,
    HIT_PARALYSES = 0x40,
    HIT_POISONS = 0x80,
    HIT_LOCKS_COMMAND = 0x200,
    HIT_STUNS = 0x400,
    HIT_ADDS_STATUS = 0x800,
    HIT_ADDS_EFFECT = 0x1000,
    HIT_CURES = 0x2000,
    HIT_EFFECT_BLOCKED = 0x8000,
    HIT_NO_EFFECT = 0x10000,
    HIT_MP_DAMAGE = 0x20000
};

enum UnitFadeFlag {
    UNIT_FADES_IN = 0x1,
    UNIT_FADES_OUT = 0x2
};

// BattleUnit::statusMask
enum UnitLock {
    UNIT_LOCKED_BREAK = 0x1,
    UNIT_LOCKED_ATTACK = 0x2,
    UNIT_LOCKED_GUARD = 0x4,
    UNIT_LOCKED_SKILL = 0x8
};

// UnitEffectHandle::flags
enum UnitEffectFlag {
    UNIT_EFFECT_OF_HOUGU = 0x1,
    UNIT_EFFECT_PLACED_EVERY_FRAME = 0x2,
    UNIT_EFFECT_OF_OTHER_SIDE = 0x8,
    UNIT_EFFECT_MOVES_PARTICLES = 0x10,
    UNIT_EFFECT_FOLLOWS_ACTOR = 0x20,
    UNIT_EFFECT_FOLLOWS_BONE = 0x40,
    UNIT_EFFECT_PLACED_ON_BONE = 0x80
};

enum UnitReact {
    UNIT_REACT_HIT = 0x1,
    UNIT_REACT_GUARD = 0x2
};

enum AilmentFlag {
    AILMENT_POISON = 0x4,
    AILMENT_PARALYSIS = 0x8,
    AILMENT_WEAKENS_ATTACK = 0x10
};

typedef struct PatternCondition {
    int a, b, c, d, e, f, g, h;
} PatternCondition;

typedef struct BattlePattern {
    int supportCmd, supportAction, supportRate;
    int commands[6];
    int rates[6];
    PatternCondition cond;
    int weight, priority;
} BattlePattern;

typedef struct EffectGroup {
    unsigned int flags[3];
} EffectGroup;

typedef struct SkillParams {
    unsigned char preview;
    int id;
    unsigned char crit;
    int hp;
    int mp;
    int reduction;
    float magicAttackMod;
    float magicDefenseMod;
    float attackMod;
    float defenseMod;
    float critMod;
    float targetCritMod;
    float multiplier;
    int damageCut;
    int startHp;
} SkillParams;

#ifdef __cplusplus
struct StatusMask {
    unsigned int bits;

    void Clear(int status) { bits &= ~(1u << status); }
};

struct BattleUnit;
extern "C" {
void BattleUnit_ClearAilment(struct BattleUnit *unit);
void BattleUnit_DeleteEffects(struct BattleUnit *unit, int mask);
}
#endif

typedef struct BattleUnit {
    REF(struct Actor) actor;
    REF(struct BattleUnit) foe;
    REF(struct BattleUnit) master;
    REF(struct BattleUnit) servant;
    int prop;
    int side;
    int kind;
    int charaId;
    int role;
    int baseId;
    char pad28[0x8];
    Vec3WA position;
    Vec3WA rotation;
    int state;
    int lastState;
    int skill;
    SkillParams params;
    int frame;
    int motionId;
    Vec3WA moveStart;
    Vec3WA moveTarget;
    int moveTime;
    int moveLength;
    int turnTarget;
    int turnMode;
    Vec3WA turnPoint;
    float turnStep;
    int foeIndex;
    UNIT_LIST(PendingEntry, pendingEntries);
    int hitDamage;
    int hitAction;
    int hitSource;
    int hitSound;
    int hitBone;
    int hitEffect;
    int hitCmdKind;
    int hitExtra;
    unsigned int actionFlags;
    int fadeFlags;
    int fadeFrame;
    int fadeFrames;
    int fadeKind;
    int totalDamage;
    unsigned int uses;
    int f128;
    char pad12C[0x4];
    float speed;
    int frames;
    int held;
    int turnDamage;
    unsigned int ailmentFlags;
    int ailmentKind;
    int ailmentTurns;
    int ailmentValue;
    int ailmentStacks;
    int ailmentSource;
#ifdef __cplusplus
    union {
        unsigned int statusMask;
        StatusMask status;
    };
#else
    unsigned int statusMask;
#endif
    int statusTypes[4];
    int statusValues[4];
    int stunTurns;
    EffectGroup effects[7];
    int effectIds[7][35];
    int effectTypes[7][35];
    int effectAmounts[7][35];
    int effectTurns[7][35];
    int actionAtk;
    REF(struct Script) script;
    REF(int) actions;
    REF(int) skills;
    REF(int) items;
    int actionTimes;
    int reactFlags;
    int condFlags;
    int chargeLevel;
    char pad1148[0x8];
    Vec3WA savedPosition;
    unsigned char positionSaved;
    char pad1161[0x3];
    char pad1164[0xC];
    char effectMatrix[4];
    char pad1174[0x3C];
    int infoRank;
    int houguCond1;
    int houguJoin1;
    int houguCond2;
    int houguJoin2;
    int houguCond3;
    int houguValue1;
    int houguValue2;
    int houguValue3;
    UNIT_LIST(UnitPattern, patterns);
    UNIT_LIST(UnitShotEvent, shotEvents);
    UNIT_LIST(UnitShakeEvent, shakeEvents);
    UNIT_LIST(UnitShowEvent, showEvents);
    unsigned char visible;
    char pad11E5[0x3];
    UNIT_LIST(UnitFreezeEvent, freezeEvents);
    UNIT_LIST(UnitSlowEvent, slowEvents);
    UNIT_LIST(UnitEffectEvent, effectEvents);
    UNIT_LIST(UnitRollEvent, rollEvents);
    UNIT_LIST(UnitFovEvent, fovEvents);
    UNIT_LIST(UnitNearEvent, nearEvents);
    UNIT_LIST(UnitFarEvent, farEvents);
    UNIT_LIST(UnitHandEvent, handEvents);
    UNIT_LIST(UnitWeaponEvent, weaponEvents);
    UNIT_LIST(UnitFaceEvent, faceEvents);
    UNIT_LIST(UnitBlinkEvent, blinkEvents);
    UNIT_LIST(UnitDamageNumberEvent, damageNumberEvents);
    UNIT_LIST(UnitFieldEvent, fieldEvents);
    UNIT_LIST(UnitScreenFadeEvent, screenFadeEvents);
    UNIT_LIST(UnitHoldEvent, holdEvents);
    UNIT_LIST(UnitFieldFadeEvent, fieldFadeEvents);
    UNIT_LIST(UnitFadeEvent, fadeEvents);
    UNIT_LIST(UnitActionVoiceEvent, actionVoiceEvents);
    UNIT_LIST(UnitMoveEvent, moveEvents);
    UNIT_LIST(UnitZoomEvent, zoomEvents);
    UNIT_LIST(UnitShiftEvent, shiftEvents);
    UNIT_LIST(UnitBloomEvent, bloomEvents);
    UNIT_LIST(UnitTextEvent, textEvents);
    UNIT_LIST(UnitPropShowEvent, propShowEvents);
    unsigned char propVisible;
    unsigned char ready;
    char pad124A[0x2];
    int hitCount;
    int damageTotal;
    int hitFlags;
    int chainRateBonus;
    UNIT_LIST(UnitMessage, messages);
    int skillHitFrame;
    int skillHitSource;
    int skillHitSound;
    int skillHitBone;
    int skillHitEffect;
    int skillHitAddsEffect;
    int skillHitAction;
    char pad127C[0x4];
    Vec3WA skillHitPosition;
    unsigned char skillHitApplies;
    unsigned char skillHitMode;
    char pad1292[0xE];
    int houguUses;
    Action support;
    int pending;
    int camBank;
    int houguPack;
    char pad12F4[0xC];
    char layout[0x60];
    unsigned char active;
    char pad1361[0x3];
    unsigned char hasTickResult;
    char pad1365[0x3];
    int tickDamage;
    int tickMpLoss;
    int tickRecovery;
    int downed;
    UNIT_LIST(BattleFilePtr, files);
    UNIT_LIST(UnitEffectHandle, effectHandles);
    int fieldLink;
    int patternIndex;
    char pad1388[0x8];
#ifdef __cplusplus
    struct Actor *GetActor() const { return actor; }

    BattleUnit *GetFoe() const { return foe; }

    BattleUnit *GetMaster() const { return master; }

    int GetKind() const { return kind; }

    int GetSide() const { return side; }

    bool IsKind(int other) const { return kind == other; }

    bool IsOnSide(int other) const { return side == other; }

    int GetAilmentFlags() const { return ailmentFlags; }

    unsigned int GetStatusMask() const { return statusMask; }

    void AddDamage(int damage) { totalDamage += damage; }

    int GetEffectId(int group, int effect)
    {
        int *ids = effectIds[0];
        return ids[group * 35 + effect];
    }

    int GetEffectTurns(int group, int effect)
    {
        int *turns = effectTurns[0];
        return turns[group * 35 + effect];
    }

    bool HasCond(int flags) const { return (condFlags & flags) != 0; }

    void SetCond(int flags) { condFlags |= flags; }

    void ClearCond(int flags) { condFlags &= ~flags; }

    bool HasReact(int flags) const { return (reactFlags & flags) != 0; }

    bool HasAilment(int flags) const { return (ailmentFlags & flags) != 0; }

    bool HasStatus(int status) const { return (statusMask & (1 << status)) != 0; }

    int GetStatusType(int status) const
    {
        const int *types = statusTypes;
        return types[status];
    }

    bool HasAnyEffect() const
    {
        for (int i = 0; i < 7; i++)
            for (int j = 0; j < 3; j++)
                if (effects[i].flags[j])
                    return true;
        return false;
    }

    void GetPosition(Vec3WA *out) const
    {
        out->x = position.x;
        out->y = position.y;
        out->z = position.z;
    }

    void AddTurnDamage()
    {
        int damage = turnDamage;
        turnDamage = 0;
        totalDamage += damage;
    }

    void SetStatus(int status, int type, int value)
    {
        statusMask |= 1 << status;
        statusTypes[status] = type;
        statusValues[status] = value;
    }

    void ClearStatus(int status)
    {
        statusMask &= ~(1 << status);
        statusValues[status] = 0;
        statusTypes[status] = 0;
    }

    void CountHit()
    {
        int count = ++hitCount;
        int limited = 0;
        bool negative = count < limited;
        if (!negative) {
            limited = 99;
            if (!(limited < count))
                limited = count;
        }
        hitCount = limited;
    }

    bool HasEffect(int group, int effect) const
    {
        int word, bit;
        Flag_Split(effect, &word, &bit);
        const EffectGroup *groups = effects;
        return (groups[group].flags[word] & (1 << bit)) != 0;
    }

    void ClearEffectFlags(int group)
    {
        for (int i = 0; i < 3; i++)
            effects[group].flags[i] = 0;
    }

    void SetEffect(int group, int effect, int id, int type, int amount, int turns)
    {
        int word, bit;
        if (group != 0 && group != 5)
            ClearEffectFlags(group);
        Flag_Split(effect, &word, &bit);
        effects[group].flags[word] |= 1 << bit;
        effectIds[group][effect] = id;
        effectTypes[group][effect] = type;
        effectAmounts[group][effect] = amount;
        effectTurns[group][effect] = turns;
    }

    void ClearEffect(int group, int effect)
    {
        int word, bit;
        Flag_Split(effect, &word, &bit);
        effects[group].flags[word] &= ~(1 << bit);
        effectTurns[group][effect] = 0;
        effectAmounts[group][effect] = 0;
        effectTypes[group][effect] = 0;
        effectIds[group][effect] = 0;
    }

    void SetAilment(int flag, int kind, int turns, int value, int source)
    {
        int stacks = ailmentStacks;
        BattleUnit_ClearAilment(this);
        ailmentStacks = stacks;
        ailmentFlags |= flag;
        ailmentKind = kind;
        ailmentTurns = turns;
        ailmentValue = value;
        ailmentSource = source;
    }

    void ClearStun()
    {
        stunTurns = 0;
        BattleUnit_DeleteEffects(this, 4);
    }

    int CountEffect(int effect) const
    {
        int count = 0;
        for (int i = 0; i < 7; i++)
            if (HasEffect(i, effect))
                count++;
        return count;
    }

    bool HasEffectInAnyGroup(int effect) const { return CountEffect(effect) > 0; }
#endif
} BattleUnit;

#endif
