#ifndef GAME_MOB_PART_H
#define GAME_MOB_PART_H

#include "game/ref.h"
#include "game/mob.h"

typedef struct MobPart {
    unsigned int flags;
    int frame;
    int blend;
    int flip;
    int priority;
    int parent;
    int f18;
    REF(int) images;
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
    float baseScaleX;
    char pad9C[0x14];
    float scaleY;
    float baseScaleY;
    char padB8[0xCC];
    LayoutColor color;
    LayoutColor colorFrom;
    LayoutColor colorTo;
    int colorFlags;
    int colorTime;
    int colorDuration;
    char pad19C[0x4];
    float mtx[16];
} MobPart;

#endif
