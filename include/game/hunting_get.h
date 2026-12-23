#ifndef GAME_HUNTING_GET_H
#define GAME_HUNTING_GET_H

#include "game/vec.h"

typedef struct HuntingGet {
    char pad0[0x34];
    unsigned char done;
    char pad35[0xF];
    void *vtable;
    void *mob;
    unsigned int flags;
    int state;
    int phase;
    int step;
} HuntingGet;

#endif
