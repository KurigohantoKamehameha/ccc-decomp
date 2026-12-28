#ifndef GAME_FIELD_DIRECTORY_H
#define GAME_FIELD_DIRECTORY_H

typedef struct FieldDirectory {
    int fileCount;
    char entries[128][0x30];
    char names[64][0x80];
    int nameCount;
    unsigned char hasServantVariant;
    unsigned char hasSakuraVariant;
    char pad380A[2];
} FieldDirectory;

typedef struct FieldMapPack {
    char pad00[0x1C0];
    char pak[0x40];
} FieldMapPack;

#endif
