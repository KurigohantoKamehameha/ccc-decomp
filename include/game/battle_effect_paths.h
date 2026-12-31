#ifndef GAME_BATTLE_EFFECT_PATHS_H
#define GAME_BATTLE_EFFECT_PATHS_H

#include "game/ref.h"

typedef struct BattleEffectPath {
    char name[0x40];
    char path[0x40];
} BattleEffectPath;

typedef struct BattleEffectPaths {
    BattleEffectPath first;
    BattleEffectPath second;
    BattleEffectPath entries[4];
} BattleEffectPaths;

typedef struct BattleEffectLoader {
    char pad00[8];
    int unitIds[4];
    char pad18[0x40];
    int unitVariants[4];
    int fieldId;
    char pad6C[0x20];
    BattleEffectPaths paths;
    int state;
    REF(struct FieldMap) fields[3];
    int fieldSlot;
    int baseFieldSlot;
    int houguFieldIds[2];
    unsigned char commonLoaded;
    unsigned char houguFieldsLoaded;
} BattleEffectLoader;

#endif
