#ifndef GAME_FIELD_DIRECTORY_H
#define GAME_FIELD_DIRECTORY_H

typedef struct FieldDirectory {
    int f0;
    char entries[0x1800];
    char names[64][0x80];
    int count;
    unsigned char f3808;
    unsigned char f3809;
    char pad380A[2];
} FieldDirectory;

typedef struct FieldMapPack {
    char pad00[0x1C0];
    char pak[0x40];
} FieldMapPack;

#endif
