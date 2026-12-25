#ifndef GAME_EFFECT_PACK_H
#define GAME_EFFECT_PACK_H

#include "game/vec.h"

typedef struct EffectTexture EffectTexture;
typedef struct EffectModel EffectModel;

typedef struct EffectPackEntry {
    const char *name;
    void *data;
} EffectPackEntry;

typedef struct EffectPackHeader {
    char magic[4];
    unsigned short version;
    char pad06[6];
    unsigned char effectCount;
    unsigned char modelCount;
    char pad0E;
    unsigned char textureCount;
} EffectPackHeader;

typedef struct EffectPackChunk {
    int size;
    unsigned char type;
    char pad05[3];
    char name[24];
    char data[1];
} EffectPackChunk;

typedef struct EffectPack {
    int id;
    const char *name;
    EffectPackEntry *effects;
    EffectTexture **textures;
    EffectModel **models;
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
