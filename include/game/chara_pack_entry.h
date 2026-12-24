#ifndef GAME_CHARA_PACK_ENTRY_H
#define GAME_CHARA_PACK_ENTRY_H

typedef struct {
    float x, y, z;
    int w;
} CharaPackVector;

typedef struct {
    unsigned int words[2];
} CharaPackBlock;

typedef union {
    struct {
        void *data;
        void *obj;
        char name[32];
        char alias[32];
        char pad48[8];
        CharaPackVector position;
        CharaPackVector rotation;
        char pad70[8];
        int id;
        int secondaryId;
        char pad80[0xAB - 0x80];
        unsigned char ready;
        unsigned char positionDirty;
        unsigned char rotationDirty;
    } fields;
    CharaPackBlock blocks[24];
} CharaPackEntry;

extern CharaPackEntry *g_CharaPackEntries;

#endif
