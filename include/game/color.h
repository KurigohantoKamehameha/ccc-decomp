#ifndef GAME_COLOR_H
#define GAME_COLOR_H

#include "game/vec.h"

typedef struct Rgba {
    unsigned char r;
    unsigned char g;
    unsigned char b;
    unsigned char a;
} Rgba;

typedef union ColorValue {
    unsigned int word;
    Rgba c;
} ColorValue;

#endif
