#ifndef GAME_ACTOR_PARAMS_H
#define GAME_ACTOR_PARAMS_H

typedef struct EquipSlot {
    short category, id;
} EquipSlot;

typedef struct MasterParam {
    short id, level;
    short baseMp;
    char pad6[0x4];
    EquipSlot equips[2];
    short maxMp, mp;
} MasterParam;

enum ServantParamFlag {
    SERVANT_HARD_HP_ADDED = 1
};

typedef struct ServantParam {
    short id, baseId, level;
    short baseStrength, baseEndurance, baseAgility, baseMagic, baseLuck;
    int baseHp;
    short baseMp;
    short strengthGrowth, enduranceGrowth, agilityGrowth, magicGrowth, luckGrowth;
    short hpGrowth, mpGrowth;
    short ailmentResist, effectResist2, effectResist3, effectResist4, effectResist5;
    short exp, money;
    short dropKind, dropId;
    char pad36[2];
    short otherDropKind, otherDropId;
    char pad3C[2];
    short rareDropRate, dropRate;
    short resourceIndex;
    short rewardFlags;
    char pad46[0x2];
    int maxHp, maxMp, hp, mp;
    int strength, endurance, agility, magic;
    short luck, flags;
} ServantParam;

typedef struct EnemyParam {
    short id, baseId, level;
    short strength, endurance, agility, magic, luck;
    short baseHp, baseMp;
    short ailmentResist, effectResist2, effectResist3, effectResist4, effectResist5;
    short exp, money;
    short dropKind, dropId;
    char pad26[2];
    short otherDropKind, otherDropId;
    char pad2C[2];
    short rareDropRate, dropRate;
    short killRanks[9];
    short resourceIndex;
    short flags;
    int maxHp, maxMp, hp, mp;
} EnemyParam;

#endif
