#ifndef GAME_MOB_PART_H
#define GAME_MOB_PART_H

typedef struct MobPart {
    unsigned int flags;
    int frame;
    int blend;
    int flip;
    int priority;
    int parent;
    int f18;
    int *images;
    int type;
    int childOffsetY;
    int imageIndex;
    int drawOrder;
    int link;
    float x;
    float baseX;
    char pad3C[0x8];
    float offsetX;
    char pad48[0xC];
    float y;
    float baseY;
    char pad5C[0x8];
    float offsetY;
    char pad68[0xC];
    float z;
    float baseZ;
    char pad7C[0x18];
    float scaleX;
    char pad98[0x18];
    float scaleY;
    char padB4[0xD0];
    int color;
    char pad188[0x18];
    float mtx[16];
} MobPart;

#endif
