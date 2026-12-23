#ifndef GAME_TYPES_H
#define GAME_TYPES_H

#include "game/vec.h"

typedef struct Color {
    unsigned char r, g, b, a;
} Color;

typedef struct Pmf {
    short delta;
    short index;
    void *fn;
} Pmf;

typedef struct StateProp {
    Pmf cur;
    Pmf prev;
    int phase;
} StateProp;

#endif
