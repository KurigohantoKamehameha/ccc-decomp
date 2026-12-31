#ifndef GAME_SELECT_H
#define GAME_SELECT_H

#include "game/ref.h"
#include "game/vec.h"

typedef struct Mob Mob;

typedef struct Select {
    char pad0[0x44];
    REF(void) vtable;
    int step;
    REF(Mob) mob;
    char indicator[96];
    int targetRow;
    int row;
    int previousRow;
    char padBC[0x4];
} Select;

#endif
