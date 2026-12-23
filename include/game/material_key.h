#ifndef GAME_MATERIAL_KEY_H
#define GAME_MATERIAL_KEY_H

#include "game/vec.h"

typedef struct MaterialKey {
    float time;
    int f4;
    int f8;
} MaterialKey;

typedef struct MaterialTrack {
    int w[8];
    int keyCount;
    int f24;
    MaterialKey *keys;
    int f2C;
} MaterialTrack;

typedef struct MaterialAnimData {
    int trackCount;
    int f4;
    float length;
    int fC;
    int f10;
    MaterialTrack *tracks;
} MaterialAnimData;

#endif
