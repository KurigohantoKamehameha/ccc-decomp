#ifndef GAME_NAV_GRID_H
#define GAME_NAV_GRID_H

#include "game/vec.h"

typedef struct NavGrid {
    char pad0[0x8];
    int width;
    int height;
    float originX;
    float originZ;
    void *cells;
    void *distances;
} NavGrid;

#endif
