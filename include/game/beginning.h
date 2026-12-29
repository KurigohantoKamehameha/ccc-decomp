#ifndef GAME_BEGINNING_H
#define GAME_BEGINNING_H

#include "game/vec.h"

typedef struct Mob Mob;

typedef struct Beginning {
    char pad0[0x34];
    unsigned char done;
    char pad35[0xF];
    void *vtable;
    Mob *mob;
    int state;
    int step;
} Beginning;

#endif
