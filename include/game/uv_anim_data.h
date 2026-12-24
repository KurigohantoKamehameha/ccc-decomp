#ifndef GAME_UV_ANIM_DATA_H
#define GAME_UV_ANIM_DATA_H

#include "game/vec.h"

typedef struct UvAnimData {
    char pad0[0x8];
    int flags;
    char padC[0xC];
    void *vtable;
    void *data;
} UvAnimData;

#endif
