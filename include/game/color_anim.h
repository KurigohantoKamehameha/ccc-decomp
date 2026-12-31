#ifndef GAME_COLOR_ANIM_H
#define GAME_COLOR_ANIM_H

#include "game/ref.h"
#include "game/vec.h"

typedef struct ColorAnimKey {
    int frame;
    float r;
    float g;
    float b;
    float a;
} ColorAnimKey;

typedef struct ColorAnimTrack {
    char pad00[0x20];
    int id;
    int keyCount;
    unsigned char hasColor;
    unsigned char hasAlpha;
    char pad2A[0x2];
    REF(ColorAnimKey) keys;
} ColorAnimTrack;

typedef struct ColorAnimData {
    int f0;
    float rate;
    int trackCount;
    REF(ColorAnimTrack) tracks;
} ColorAnimData;

typedef struct ColorAnim {
    REF(void) data;
} ColorAnim;

#endif
