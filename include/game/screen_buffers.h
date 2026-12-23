#ifndef GAME_SCREEN_BUFFERS_H
#define GAME_SCREEN_BUFFERS_H

#include "game/vec.h"

typedef struct ScreenBuffers {
    int shownOffset;
    void *frame;
    int work0;
    int work1;
    int work2;
    void *allStatus;
} ScreenBuffers;

#endif
