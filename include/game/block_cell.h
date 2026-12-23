#ifndef GAME_BLOCK_CELL_H
#define GAME_BLOCK_CELL_H

#include "game/vec.h"

typedef struct BlockCell {
    int count;
    int indices[6];
} BlockCell;

#endif
