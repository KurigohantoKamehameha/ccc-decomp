#ifndef GAME_TASK_H
#define GAME_TASK_H

#include "game/types.h"

typedef struct Task {
    char pad0[0x44];
    void *vt;
} Task;

#endif
