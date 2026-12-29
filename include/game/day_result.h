#ifndef GAME_DAY_RESULT_H
#define GAME_DAY_RESULT_H

#include "game/vec.h"

#include "game/panel_surface.h"

typedef struct Mob Mob;

typedef struct DayResult {
    char pad0[0x44];
    void *vtable;
    Mob *mob;
    char pad4C[0x4];
    Surface surface;
    int animFlags;
    int activeState;
    int nextState;
    int state;
    int step;
    char padB4[0x4];
    int file;
    char padBC[0x4];
} DayResult;

#endif
