#ifndef GAME_DAY_RESULT_H
#define GAME_DAY_RESULT_H

#include "game/ref.h"
#include "game/vec.h"

#include "game/panel_surface.h"

typedef struct Mob Mob;

typedef struct DayResult {
    char pad0[0x44];
    REF(void) vtable;
    REF(Mob) mob;
    char pad4C[0x4];
    Surface surface;
    int animFlags;
    int activeState;
    int nextState;
    int state;
    int step;
    int fB4;
    int file;
    char padBC[0x4];
} DayResult;

#endif
