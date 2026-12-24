#ifndef GAME_BATTLE_PARAM_H
#define GAME_BATTLE_PARAM_H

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
