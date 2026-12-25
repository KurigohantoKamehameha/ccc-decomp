#ifndef GAME_UV_ANIM_DATA_H
#define GAME_UV_ANIM_DATA_H

#include "game/vec.h"

typedef struct UvAnimKey {
    int frame;
    float x;
    float y;
    float rot;
} UvAnimKey;

typedef struct UvAnimTrack {
    char pad[0x40];
    int id;
    int keyCount;
    UvAnimKey *keys;
} UvAnimTrack;

typedef struct UvAnimData {
    char pad0[0x8];
    int flags;
    char padC[0xC];
    void *vtable;
    void *data;
} UvAnimData;

#endif
