#ifndef GAME_LAYOUT_H
#define GAME_LAYOUT_H

#include "game/ref.h"
#include "game/mob.h"
#include "game/vec.h"

typedef struct LayoutPart {
    float x, y, z;
    int padC;
    int image;
    LayoutColor startColor;
    LayoutColor color;
    LayoutColor targetColor;
    int flags;
    int f24;
    int alphaStep;
    unsigned char maxAlpha;
    unsigned char minAlpha;
    short pad2E;
} LayoutPart;

typedef struct LayoutBind {
    short first;
    short second;
    int kind;
} LayoutBind;

typedef struct Layout {
    REF(Mob) mob;
    unsigned int flags;
    int motion;
    int resourceId;
    int packId;
    int imageBank;
    int motionFrames;
    REF(LayoutPart) parts;
    REF(LayoutBind) binds;
    int partCount;
    int step;
    int f2C;
    float fade;
    float fadeStep;
    char pad38[0x8];
    Vec2A pos;
    unsigned char shared;
    char pad51[0xF];
} Layout;

#endif
