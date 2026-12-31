#ifndef GAME_POEM_TASK_H
#define GAME_POEM_TASK_H

#include "game/ref.h"
#include "game/vec.h"

#include "game/layout.h"

#include "game/poem_light_source.h"

typedef struct PoemTask {
    char pad0[0x10];
    int phase;
    char pad14[0x20];
    unsigned char done;
    char pad35[0xF];
    REF(void) vtable;
    PoemLightSource lightSource;
    Layout layout;
    char state[0x10];
    int step;
    char padC4[0x4];
    int fC8;
    unsigned char finished;
    unsigned char ownsEffects;
    char padCE[0x2];
    int effectPack;
    char padD4[0xC];
} PoemTask;

#endif
