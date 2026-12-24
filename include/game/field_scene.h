#ifndef GAME_FIELD_SCENE_H
#define GAME_FIELD_SCENE_H

#include "game/vec.h"

#include "game/script_state.h"

typedef struct FieldScene {
    char pad0[0x4];
    void * children;
    char pad8[0x2C];
    unsigned char done;
    char pad35[0xF];
    void *vtable;
    unsigned int flags;
    int state;
    int areaId;
    int pointTable;
    void * pointNames;
    int scriptTable;
    char pad60[0x4];
    int enemyRank;
    int enemyKind;
    char pad6C[0x4];
    int subScript;
    int redEnemyWins;
    void * screenTask;
    char pad7C[0x4];
    Script script;
    int battleId;
    int battleFlags;
    int slotIds[4];
    int paramIds[4];
    int paramOffsets[4];
    int f198[4];
    int modelVariants[4];
    int costumes[4];
    int battleArea;
    int turnLimit;
    int outcome;
    int actionCount;
    int perfectFlags;
    int unitParams[4];
    int f1EC;
    unsigned char skipNext;
    unsigned char padToggle;
    char pad1F2[0x2];
    int fadeOutFrames;
    int fadeInFrames;
    int whiteFade;
    unsigned char scriptFlag;
    char pad201[0x3];
} FieldScene;

#endif
