#ifndef GAME_EFFECT_PACK_H
#define GAME_EFFECT_PACK_H

#include "game/ref.h"
#include "game/vec.h"

enum EffectPackFlag {
    EFFECT_PACK_FREED_WHEN_UNUSED = 1,
    EFFECT_PACK_BATTLE = 4
};

enum EffectPackChunkType {
    EFFECT_CHUNK_END,
    EFFECT_CHUNK_EFFECT,
    EFFECT_CHUNK_MODEL,
    EFFECT_CHUNK_MOTION,
    EFFECT_CHUNK_TEXTURE
};

typedef struct EffectTexture EffectTexture;
typedef struct EffectModel EffectModel;

typedef struct EffectPackEntry {
    REF(const char) name;
    REF(void) data;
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
    REF(const char) name;
    REF(EffectPackEntry) effects;
    REF(REF(EffectTexture)) textures;
    REF(REF(EffectModel)) models;
    int f14;
    int flags;
    unsigned short refCount;
    unsigned char effectCount;
    unsigned char textureCount;
    unsigned char modelCount;
    char pad21[0x3];
} EffectPack;

typedef struct EffectPackPool {
    REF(EffectPack) items;
    int capacity;
    int count;
} EffectPackPool;

#endif
