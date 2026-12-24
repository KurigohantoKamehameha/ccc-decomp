#ifndef GAME_EFFECT_PACK_H
#define GAME_EFFECT_PACK_H

#include "game/vec.h"

typedef struct EffectPack {
    int id;
    int name;
    void *effects;
    void *textures;
    void *models;
    int f14;
    int flags;
    unsigned short refCount;
    unsigned char effectCount;
    unsigned char textureCount;
    unsigned char modelCount;
    char pad21[0x3];
} EffectPack;

typedef struct EffectPackPool {
    EffectPack *items;
    int capacity;
    int count;
} EffectPackPool;

#endif
