#ifndef GAME_NAV_GRID_H
#define GAME_NAV_GRID_H

#include "game/ref.h"
#include "game/vec.h"

enum NavGridFlag {
    NAV_GRID_RELOCATED = 1
};

typedef struct NavGrid {
    unsigned int flags;
    int cellCount;
    int width;
    int height;
    float originX;
    float originZ;
    REF(int) cells;
    REF(REF(short)) routes;
} NavGrid;

#endif
