#ifndef GAME_MOB_H
#define GAME_MOB_H

#include "game/vec.h"

typedef struct Mob {
    unsigned int flags;
    void *layout;
    void *keys;
    void *anim;
    int packIndex;
    int animIndex;
    int packCount;
    int *packs;
    int time;
    int step;
    float scale;
    int f2C;
    int extraFrames;
    char pad34[0xC];
    Mat4 matrix;
    int f80[16];
    void *f0C0;
    char padC4[0xC];
} Mob;

#endif
