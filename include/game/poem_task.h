#ifndef GAME_POEM_TASK_H
#define GAME_POEM_TASK_H

#include "game/vec.h"

#include "game/layout.h"

typedef struct PoemTask {
    char pad0[0x10];
    int phase;
    char pad14[0x30];
    void *vtable;
    char f48[8];
    Layout layout;
    char state[0x10];
    int step;
    char padC4[0x8];
    unsigned char done;
    unsigned char effect;
    char padCE[0x2];
    int effectPack;
    char padD4[0xC];
} PoemTask;

#endif
