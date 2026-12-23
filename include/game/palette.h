#ifndef GAME_PALETTE_H
#define GAME_PALETTE_H

#include "game/vec.h"

typedef struct Palette {
    unsigned short format;
    unsigned short count;
    int size;
    int f8;
    void *colors;
} Palette;

#endif
