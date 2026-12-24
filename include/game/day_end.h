#ifndef GAME_DAY_END_H
#define GAME_DAY_END_H

#include "game/vec.h"

#include "game/layout.h"

typedef struct DayEnd {
    char pad0[0x10];
    int phase;
    char pad14[0x20];
    unsigned char done;
    char pad35[0xF];
    void *vtable;
    char pad48[0x8];
    Layout layout;
    char state[0x10];
    int step;
    char padC4[0x4];
    int seHandle;
    unsigned char finished;
    char padCD[0x3];
} DayEnd;

#endif
