#ifndef GAME_CHARA_PACK_ENTRY_H
#define GAME_CHARA_PACK_ENTRY_H

#include "game/ref.h"
#include "game/bool.h"

typedef struct CharaPackVector {
    float x, y, z;
    int w;
} CharaPackVector;

typedef struct CharaPackBlock {
    unsigned int words[2];
} CharaPackBlock;

typedef struct CharaPackInfo {
    REF(void) data;
    REF(struct Actor) obj;
    char name[32];
    char alias[32];
    int role;
    char pad4C[4];
    CharaPackVector position;
    CharaPackVector rotation;
    int state;
    int side;
    int id;
    int secondaryId;
    int linkId;
    int paramIndex;
    int costume;
    int variant;
    int level;
    int spawn;
    int f98;
    int battleEnemyId;
    int scriptMarker;
    int params;
    bool player;
    bool quiet;
    bool force;
    unsigned char ready;
    unsigned char positionDirty;
    unsigned char rotationDirty;
    unsigned char immediate;
    unsigned char fAF;
    bool altData;
    bool async;
    char padB2[0xE];
} CharaPackInfo;

typedef union CharaPackEntry {
    CharaPackInfo fields;
    CharaPackBlock blocks[24];
} CharaPackEntry;

extern REF(CharaPackEntry) g_CharaPackEntries;

#endif
