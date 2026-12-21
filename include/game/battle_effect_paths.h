#ifndef GAME_BATTLE_EFFECT_PATHS_H
#define GAME_BATTLE_EFFECT_PATHS_H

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
    int f8[4];
    char pad18[0x40];
    int f58[4];
    int f68;
    char pad6C[0x20];
    BattleEffectPaths paths;
    int state;
} BattleEffectLoader;

#endif
