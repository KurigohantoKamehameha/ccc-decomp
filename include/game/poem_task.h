#ifndef GAME_POEM_TASK_H
#define GAME_POEM_TASK_H

#include "game/vec.h"

#include "game/layout.h"

typedef struct PoemTask {
    char pad0[0x10];
    int f10;
    char pad14[0x30];
    void *vtable;
    char pad48[0x8];
    Layout layout;
    char state[0x10];
    int step;
    char padC4[0x8];
    unsigned char fCC;
    unsigned char fCD;
    char padCE[0x2];
    int fD0;
    char padD4[0xC];
} PoemTask;

#endif
