#ifndef GAME_BATTLE_UNIT_H
#define GAME_BATTLE_UNIT_H

#include "game/action.h"
#include "game/vec.h"

#ifndef UNIT_LIST
#define UNIT_LIST(type, name) int name
#endif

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

typedef struct BattleUnit {
    struct Actor *actor;
    struct BattleUnit *foe;
    struct BattleUnit *master;
    struct BattleUnit *servant;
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
    unsigned int statusMask;
    int statusTypes[4];
    int statusValues[4];
    int stunTurns;
    EffectGroup effects[7];
    int effectIds[7][35];
    int effectTypes[7][35];
    int effectAmounts[7][35];
    int effectTurns[7][35];
    int actionAtk;
    void *script;
    int *actions;
    int *skills;
    int *items;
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
    UNIT_LIST(UnitCameraEvent, cameraEvents);
    UNIT_LIST(UnitEvent11DC, events11DC);
    UNIT_LIST(UnitEvent11E0, events11E0);
    unsigned char visible;
    char pad11E5[0x3];
    UNIT_LIST(UnitEvent11E8, events11E8);
    UNIT_LIST(UnitEvent11EC, events11EC);
    UNIT_LIST(UnitEffectEvent, effectEvents);
    UNIT_LIST(UnitEvent11F4, events11F4);
    UNIT_LIST(UnitEvent11F8, events11F8);
    UNIT_LIST(UnitEvent11FC, events11FC);
    UNIT_LIST(UnitEvent1200, events1200);
    UNIT_LIST(UnitHandEvent, handEvents);
    UNIT_LIST(UnitWeaponEvent, weaponEvents);
    UNIT_LIST(UnitEvent120C, events120C);
    UNIT_LIST(UnitEvent1210, events1210);
    UNIT_LIST(UnitEvent1214, events1214);
    UNIT_LIST(UnitEvent1218, events1218);
    UNIT_LIST(UnitEvent121C, events121C);
    UNIT_LIST(UnitEvent1220, events1220);
    UNIT_LIST(UnitEvent1224, events1224);
    UNIT_LIST(UnitEvent1228, events1228);
    UNIT_LIST(UnitEvent122C, events122C);
    UNIT_LIST(UnitMoveEvent, moveEvents);
    UNIT_LIST(UnitEvent1234, events1234);
    UNIT_LIST(UnitEvent1238, events1238);
    UNIT_LIST(UnitEvent123C, events123C);
    UNIT_LIST(UnitTextEvent, textEvents);
    UNIT_LIST(UnitEvent1244, events1244);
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
} BattleUnit;

#endif
