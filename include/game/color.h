#ifndef GAME_COLOR_H
#define GAME_COLOR_H

#include "game/byte_order.h"
#include "game/vec.h"

typedef struct Rgba {
    RGBA_BYTES;
} Rgba;

typedef union ColorValue {
    unsigned int word;
    Rgba c;
} ColorValue;

#endif
