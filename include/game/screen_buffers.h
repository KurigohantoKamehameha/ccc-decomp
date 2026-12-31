#ifndef GAME_SCREEN_BUFFERS_H
#define GAME_SCREEN_BUFFERS_H

#include "game/ref.h"
#include "game/vec.h"

typedef struct ScreenBuffers {
    int shownOffset;
    REF(void) frame;
    int work0;
    int work1;
    int work2;
    REF(void) allStatus;
} ScreenBuffers;

#endif
