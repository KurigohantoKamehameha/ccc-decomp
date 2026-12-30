#ifndef GAME_BATTLE_PARAM_H
#define GAME_BATTLE_PARAM_H

enum BattleOutcome {
    BATTLE_WON,
    BATTLE_LOST,
    BATTLE_ESCAPED
};

enum BattleParamFlag {
    BATTLE_KEEPS_MUSIC = 0x4,
    BATTLE_AUTO = 0x40,
    BATTLE_ENEMY_STUNNED = 0x200,
    BATTLE_ENEMY_UNDYING = 0x400,
    BATTLE_UNLOCKS_HOUGU = 0x2000,
    BATTLE_ENEMY_STUNNED_LONGER = 0x4000,
    BATTLE_FROM_FIELD = 0x10000,
    BATTLE_FROM_EVENT = 0x20000,
    BATTLE_POISON_TRAP_ON = 0x40000,
    BATTLE_STUN_TRAP_ON = 0x80000,
    BATTLE_ZONE_TRAP_ON = 0x100000
};

typedef struct BattleParam {
    int battleId;
    unsigned int flags;
    int slotIds[4];
    int paramIds[4];
    int paramOffsets[4];
    int f38[4];
    int modelVariants[4];
    int costumes[4];
    int battleArea;
    int turnLimit;
    int outcome;
    int actionCount;
    int perfectFlags;
    int unitParams[4];
} BattleParam;

#endif
