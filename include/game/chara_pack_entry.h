#ifndef GAME_CHARA_PACK_ENTRY_H
#define GAME_CHARA_PACK_ENTRY_H

typedef struct CharaPackVector {
    float x, y, z;
    int w;
} CharaPackVector;

typedef struct CharaPackBlock {
    unsigned int words[2];
} CharaPackBlock;

typedef struct CharaPackInfo {
    void *data;
    void *obj;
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
    unsigned char player;
    unsigned char quiet;
    unsigned char force;
    unsigned char ready;
    unsigned char positionDirty;
    unsigned char rotationDirty;
    unsigned char immediate;
    unsigned char fAF;
    unsigned char altData;
    unsigned char async;
    char padB2[0xE];
} CharaPackInfo;

typedef union CharaPackEntry {
    CharaPackInfo fields;
    CharaPackBlock blocks[24];
} CharaPackEntry;

extern CharaPackEntry *g_CharaPackEntries;

#endif
