#ifndef GAME_BEGINNING_H
#define GAME_BEGINNING_H

#include "game/ref.h"
#include "game/vec.h"

typedef struct Mob Mob;

typedef struct Beginning {
    char pad0[0x34];
    unsigned char done;
    char pad35[0xF];
    REF(void) vtable;
    REF(Mob) mob;
    int state;
    int step;
} Beginning;

#endif
