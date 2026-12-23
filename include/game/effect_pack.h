#ifndef GAME_EFFECT_PACK_H
#define GAME_EFFECT_PACK_H

#include "game/vec.h"

typedef struct EffectPack {
    int id;
    int f4;
    void *textures;
    void *files;
    void *models;
    int f14;
    int flags;
    unsigned short refCount;
    unsigned char textureCount;
    unsigned char fileCount;
    unsigned char modelCount;
    char pad21[0x3];
} EffectPack;

#endif
