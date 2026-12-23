#ifndef GAME_SELECT_H
#define GAME_SELECT_H

#include "game/vec.h"

typedef struct Select {
    char pad0[0x44];
    void *vtable;
    int f48;
    void *mob;
    char f50[96];
    int fB0;
    int row;
    int fB8;
} Select;

#endif
