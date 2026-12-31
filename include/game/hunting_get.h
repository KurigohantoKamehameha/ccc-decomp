#ifndef GAME_HUNTING_GET_H
#define GAME_HUNTING_GET_H

#include "game/ref.h"
#include "game/vec.h"

enum HuntingGetFlag {
    HUNTING_GET_IS_TITLE = 1
};

typedef struct Mob Mob;

typedef struct HuntingGet {
    char pad0[0x34];
    unsigned char done;
    char pad35[0xF];
    REF(void) vtable;
    REF(Mob) mob;
    unsigned int flags;
    int state;
    int phase;
    int step;
} HuntingGet;

#endif
