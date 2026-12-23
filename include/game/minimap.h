#ifndef GAME_MINIMAP_H
#define GAME_MINIMAP_H

#include "game/vec.h"

typedef struct Minimap {
    void *files;
    void *grid;
    void *resources;
    char padC[0x8];
    void *tiles;
    char pad18[0x8];
    void *cells;
} Minimap;

#endif
