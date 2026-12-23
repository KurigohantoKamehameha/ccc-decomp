#ifndef GAME_SCREEN_BUFFERS_H
#define GAME_SCREEN_BUFFERS_H

#include "game/vec.h"

typedef struct ScreenBuffers {
    int f0;
    void *frame;
    int f8;
    int fC;
    int f10;
    void *allStatus;
} ScreenBuffers;

#endif
